# Profiling Single_crystal on GH200

Step 0 found Single_crystal slow in every batched GPU loop
([step0/](../step0/README.md#single_crystal-in-the-batched-loop)). These are nsys and ncu profiles of Test_SX, taken to
find out why. GH200 480GB, NVHPC 26.1.

## What was run

Two builds of `Test_SX.instr`:

| Folder | Build | Kernel with Single_crystal |
|---|---|---|
| [Standard/](Standard/) | default loop, `--openacc` | `raytrace_all_18341` (the whole instrument) |
| [FUNNEL2/](FUNNEL2/) | McCode branch [`funnel-atomic-compaction`](https://github.com/mccode-dev/McCode/tree/funnel-atomic-compaction), `--openacc --funnel -DFUNNEL_KBREAK=1` | `raytrace_all_funnel_18557` (Single_crystal only) |

Both were built with `-gpu=ptxinfo` (`compile.log`), and again with `-gpu=lineinfo` for ncu (`compile2.log`). Both ran
1e7 rays in batches of 1e6, seed 1000, `lambda=5 directbeam=0`, and gave identical monitor values. The ncu runs
profiled launches 2 and 3 with `--set full`, with `order=0` and `order=1`. The `.ncu-rep` files are too large for git.
[`ncu_table.py`](ncu_table.py) makes the table below from them.

## nsys and ptxinfo

| | Standard | FUNNEL2 |
|---|---:|---:|
| GPU time, kernel with Single_crystal (10 batches) | 1.030 s | 1.013 s |
| GPU time, all kernels | 1.030 s | 1.14 s |
| Registers per thread | 254 | 223 |
| Stack frame per thread | 24 016 B | 21 600 B |
| Spills | 8 B | 0 |

The kernel time per batch varies from 74 to 127 ms in both builds. Of FUNNEL2's extra 11 %, about half is in the first
batch: `funnel_compact` and the kernel before Single_crystal take 20–30 ms there and 1–2 ms afterwards.

## ncu

Averages over the two profiled launches:

| Metric | Standard `order=0` | FUNNEL2 `order=0` | Standard `order=1` | FUNNEL2 `order=1` |
|---|---:|---:|---:|---:|
| Kernel time per batch | 150 ms | 145 ms | 5.7 ms | 1.7 ms |
| Warp instructions | 6.4 G | 6.2 G | 0.42 G | 0.26 G |
| **Active threads per instruction (of 32)** | **2.8** | **2.1** | 21 | 17 |
| Occupancy limit from registers | 12.5 % | 12.5 % | 12.5 % | 12.5 % |
| Warps active (of the hardware maximum) | 5.3 % | 5.2 % | 11 % | 11 % |
| Issue slots used | 21 % | 21 % | 9 % | 20 % |
| Largest stall, per issued instruction | wait 3.3 | wait 3.4 | no instruction 13.6 | wait 3.2 |
| Local-memory loads / stores | 26 M / 54 M | 26 M / 54 M | 0.5 M / 2.9 M | 0.5 M / 2.9 M |

Local memory hits L1 for 99.9 % of loads and 99.5 % of stores, at under 0.4 % of peak bandwidth. Memory throughput
overall is about 2 % of peak.

## What it shows

- **Divergence is the cost.** With `order=0` a ray can scatter any number of times inside the crystal. A few rays in
  a warp loop for a long time while the others are done, so on average only 2–3 of 32 threads do useful work. With
  `order=1`, which stops after one event, 17–21 are busy, and the kernel is 25–85× faster.
- **FUNNEL isn't the problem.** At the same batch size, the Single_crystal kernel does the same work in the same time
  in both loops. Step 0's gap between FUNNEL and mode a comes from batching: in one large launch, warps with
  long-running rays overlap with new work; in batches of 1e6, each batch waits for its slowest warps.
- **Occupancy is low on two counts.** 223–254 registers per thread cap it at 12.5 % of the warps an SM can hold, and
  only 5 % are active, because the end of each batch waits on a few long-running warps.
- **Ruled out:** local memory and the large stack frame, and memory bandwidth in general. The largest stall, "wait",
  is on dependent arithmetic.

## What could help

1. **Fewer registers.** `-gpu=maxregcount:128` would double the occupancy limit, so more warps hide each other's
   divergence. It may cause spills. Test below.
2. **Larger batches.** Measured in step 0: batches of 1e7 instead of 1e6 halve the slowdown.
3. **One scattering event per launch.** Each launch would do one event per ray; rays still scattering are compacted
   and launched again, so warps stay full. This is the work queue of
   [RECIPE.md §6](../RECIPE.md#6-draft-idea-double-buffered-work-queue) applied inside one component, so it is a
   design change, not a quick test.

## Test: register limit

Build two more folders next to these, from the same env, with NVHPC loaded. In each, put a copy of `Test_SX.instr`
and `YBaCuO.lau`, then:

`Standard_r128/`:
```bash
mcrun --openacc --D2=-gpu=ptxinfo --D3=-gpu=maxregcount:128 --cogen="$CONDA_PREFIX/bin/mcstas" -c -y -n0 Test_SX.instr lambda=5 directbeam=0 > compile.log 2>&1
```
`FUNNEL2_r128/`:
```bash
mcrun --openacc --funnel --D1=-DFUNNEL_KBREAK=1 --D2=-gpu=ptxinfo --D3=-gpu=maxregcount:128 --cogen="$CONDA_PREFIX/bin/mcstas" -c -y -n0 Test_SX.instr lambda=5 directbeam=0 > compile.log 2>&1
```

Check `compile.log` for the Single_crystal kernel's registers and spill bytes. Then time all four builds on step 0's
cases 1 and 4 (1e8 rays), with the default loop also in one launch, from the folder above them:
```bash
for d in Standard Standard_r128 FUNNEL2 FUNNEL2_r128; do for o in 0 1; do for gl in 1e6 1e7 max; do
  case $d$gl in FUNNEL*max) continue;; esac
  g=$([ $gl = max ] || echo --gpu_innerloop=$gl)
  (cd $d && rm -rf t && /usr/bin/time -o t.time -f "$d order=$o batch=$gl %e s" ./Test_SX.out -y -n 1e8 -s 1000 $g -d t lambda=5 directbeam=0 order=$o > t.log 2>&1; cat t.time; grep -m1 Sph_mon_I t.log)
done; done; done 2>&1 | tee r128.txt
```
That is 20 runs, about 5 minutes. If 128 registers helps without large spills, 96 or 64 is the next step.

### Result

ptxinfo for the Single_crystal kernel: 128 registers in both builds (was 254 and 223), with spills of about 2 KB per
thread (Standard 2032 B stored / 2112 B loaded, FUNNEL2 1840 / 1424 B; before, 8 / 8 and 0 / 0). The generated C is
unchanged. All 20 runs give the same `Sph_mon` values as the uncapped builds. Times for 1e8 rays
([`r128.txt`](r128.txt)):

| Build | `order=0` 1e6 | `order=0` 1e7 | `order=0` one launch | `order=1` 1e6 | `order=1` 1e7 | `order=1` one launch |
|---|---:|---:|---:|---:|---:|---:|
| Standard | 10.70 s | 4.93 s | 3.92 s | 0.94 s | 1.14 s | 1.18 s |
| **Standard_r128** | 10.01 s | **3.98 s** | **3.36 s** | **0.67 s** | **0.65 s** | **0.67 s** |
| FUNNEL2 | 11.25 s | 6.69 s | – | 1.52 s | 1.88 s | – |
| **FUNNEL2_r128** | 10.75 s | **5.00 s** | – | 1.55 s | 1.88 s | – |

- **The register cap pays, despite the spills.** With `order=0` it saves 14–25 % at 1e7 or in one launch. With
  `order=1` the default loop gains 29–45 %. It is nowhere slower.
- **Batches of 1e6 gain only 4–6 %:** the end of each batch still waits for a few long-running warps.
- **FUNNEL with `order=1` doesn't change.** Its time is in FUNNEL's fixed costs, its 16 other kernels and the larger
  buffer (1e7 is slower than 1e6), not in Single_crystal.
- **FUNNEL stays behind the default loop with `order=0`:** capped, 5.00 s at 1e7 against 3.36 s in one launch.

`-gpu=maxregcount` applies to the whole build, so it could slow down instruments that fit in 255 registers without
spilling. Step 0 modes a128 and h128 test it on every instrument.

