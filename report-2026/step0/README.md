# Step 0 on a GPU node: is it launch size, batching or kernel size?

These runs check which of the three changes from the hackathon gave the speedup. See [../RECIPE.md](../RECIPE.md#0-before-writing-any-code-measure).

Each instrument is compiled once per mode. Each `%Test` case is then run `REPS` times with the same `--seed` and
ncount, and the wall time is recorded.

| Mode | Build | `--gpu_innerloop` | Tests |
|---|---|---|---|
| a | default | INT_MAX (one launch) | baseline |
| b | default | `GL` (1e6) | launch size alone |
| c | `--funnel` | `GL` | batching with today's kernels |
| d1, d3, d10 | `--funnel` + `-DFUNNEL_KBREAK=N` | `GL` | a kernel every N components |
| e, e1 | as c and d1, + `-DFUNNEL_ATOMIC` | `GL` | atomic-capture compaction at SPLIT |
| f, f1 | as c and d1, + `-DFUNNEL_EXACTSPLIT` | `GL` | exact `SPLIT N`, in rounds ([../FUNNEL-SPLIT.md](../FUNNEL-SPLIT.md)) |
| g, g1 | as f and f1, + `-DFUNNEL_ATOMIC` | `GL` | exact `SPLIT N` with atomic compaction |
| h | as g, + `-DFUNNEL_LOCALCOPY` | `GL` | each kernel holds its ray in a thread-local copy |
| h1 | as h, + `-DFUNNEL_KBREAK=1` | `GL` | local copy with one kernel per component |
| a128, h128 | as a and h, + `-gpu=maxregcount:128` | as a, h | at most 128 registers per thread |

The instruments are ILL_H22, PSI_DMC, Test_SX (all six `%Test` cases), Tomography, mini, templateNMX and BNL_H8.

[`kbreak.patch`](kbreak.patch) adds the mode-d kernel breaks to `cogen_rt_funnel()`. It does nothing unless
`-DFUNNEL_KBREAK=N` is set, so modes a–c run today's code unchanged.

[`atomic.patch`](atomic.patch) adds an experimental compaction to FUNNEL's `sort_absorb_last()` in `mccode-r.c`. With
`-DFUNNEL_ATOMIC`, one thread per ray claims its target slot with `#pragma acc atomic capture`, instead of 1024
threads each working through a block of rays. The order of rays after compaction, and so the random states that
SPLIT copies inherit, is then no longer deterministic on GPU. On CPU, the atomic variant gave PSI_DMC and BNL_H8
values within about 1σ of FUNNEL, and identical values on Test_SX.

**Adding the atomic modes to an existing setup.** Pull, then with NVHPC unloaded rerun `./step0.sh setup`: it applies
every `*.patch` not yet applied, and reuses the env. Then load NVHPC, and run the new modes plus mode c as a control.
The run takes about 45 minutes:
```bash
MODES="c e e1" REPS=1 ./step0.sh run && ./step0.sh summary
```
Keep the same ncount (`SCALE=1`) and work folder: e and e1 then compare directly with the a, c and d1 results
already in `results.csv`, and the c binary is reused. One rep is enough, because repeats of the long runs agreed
within 1 %. The new c rep checks that the machine still runs as fast as on the first day.

**Adding the exact-SPLIT modes.** [`split.patch`](split.patch) changes the code generator, so this time setup has to
rebuild: pull, unload NVHPC, run `./step0.sh setup`, then load NVHPC. Existing binaries stay valid, because everything
the patches add is inactive without its define. Mode f traces the full `SPLIT N` work, so on SPLIT instruments it takes
about as long as mode a. Modes g and g1 add atomic compaction, which mode e showed to be much faster at a SPLIT.
Expect about an hour for all four:
```bash
MODES="f f1 g g1" REPS=1 ./step0.sh run && ./step0.sh summary
```
Judge f against a by FOM and event count N, not by time against c.

**Single_crystal from the `single-crystal-reservoir-selection` branch.** That branch's commit
[`accba9123`](https://github.com/mccode-dev/McCode/commit/accba9123) picks the reflection with a weighted reservoir
draw during the search. That removes the per-thread list `struct tau_data T[MCSX_REFL_SLIST_SIZE]` (128 entries) from
TRACE. [`reservoir/Single_crystal.comp`](reservoir/Single_crystal.comp) is the branch's component backported to this
runtime, with the branch's `MCGPU` guards replaced by `OPENACC`; the OpenMP-target parts stay inactive.
`COMPS_DIR` copies it next to each instrument, where it takes precedence over the library component. Use a separate
work folder, so the binaries and results don't mix with the library runs:
```bash
CASES="Tests_samples/Test_SX 1e8
Templates/templateNMX 1e8" WORK=$PWD/step0-work-reservoir COMPS_DIR=$PWD/reservoir MODES="a c e g" REPS=1 ./step0.sh run
```
```bash
WORK=$PWD/step0-work-reservoir ./step0.sh summary
```
Expect about 40 minutes. To check that the backport was used, `grep -c hkl_search_select` on a generated `.c` file
should give more than 0. On macOS arm64 CPU, the backport agreed with the library component on Test_SX over 8 seeds:
0.4σ with `order=0` and 0.0σ with `order=1`, with equal error bars and equal run time.

**The ray-state round trip (mode h).** The default loop traces each ray in a thread-local copy (`particleN` in the
generated `raytrace_all`), which the compiler can keep in registers. Every FUNNEL kernel instead works through a
pointer into the global buffer, `&particles[pidx]`, so each access to the ray's state is a global memory access.
[`localcopy.patch`](localcopy.patch), `-DFUNNEL_LOCALCOPY`, copies the ray into a local at the start of each FUNNEL
kernel and writes it back at the end. On CPU it gives identical results to g. Mode h is g with it. It changes the code generator, so setup has to rebuild: pull, unload
NVHPC, run `./step0.sh setup`, then load NVHPC. Then, about 30 minutes for all instruments:
```bash
MODES="h" REPS=1 ./step0.sh run && ./step0.sh summary
```
Compare h with g, at the same batch size of 1e6.

**The register cap and kernel breaks with the local copy (modes a128, h128, h1).** Profiling showed that Single_crystal's kernels need 223–254 registers per
thread, which caps occupancy at 12.5 %. Capping them at 128 made Test_SX 14–45 % faster, despite spills
([Single_crystal/](../Single_crystal/README.md#result)). The cap applies to every kernel, so it has to be checked on
every instrument. Mode h1 tests the local copy together with one kernel per component, which h couldn't. A `--D`
value can hold several flags when the space between them is escaped (`--D1=-DA\ -DB`); `step0.sh` keeps such escapes.
None of the three needs a rebuild. Expect about 40 minutes:
```bash
MODES="a128 h128 h1" REPS=1 ./step0.sh run && ./step0.sh summary
```
Compare a128 with a, h128 with h, and h1 with h and g1. Results should be identical; where a capped mode is slower,
check the spill bytes per kernel with `-gpu=ptxinfo`.

## Procedure

1. **Get a GPU node** with NVIDIA HPC SDK. **Don't load it yet**: McStas does not build while `nvc` is loaded, but
   the code generator built with the conda compilers works fine once NVHPC is loaded afterwards. An interactive
   allocation is easiest. On a batch system, run setup on its own, then wrap steps 4–5 in your site's job script.
2. **Get the scripts:**
   ```bash
   git clone https://github.com/mccode-dev/Helmholtz2025.git
   ```
   ```bash
   cd Helmholtz2025/report-2026/step0
   ```
3. **Set up, once (about 15 min).** This creates the micromamba/conda env `mccode-step0` from conda-forge McStas.
   It then gets McCode at `8fdd1c191` into `step0-work/McCode`, applies `kbreak.patch`, and builds and installs McStas
   into the env with `devel/bin/mccode-build-conda`. It stops if `nvc` is on PATH.

   Where McCode comes from: if a McCode checkout sits next to Helmholtz2025 (`../../../McCode`, or set
   `MCCODE_SRC`), setup adds a detached `git worktree` of it. Your checkout's branch and files are not touched, and it
   fetches only if the commit is missing. Otherwise setup clones from GitHub. Afterwards, `git worktree remove`
   removes the worktree.
   ```bash
   ./step0.sh setup
   ```
   Then load NVHPC (e.g. `module load nvhpc`). `run` stops if `nvc` is missing.
4. **Quick pass first, to see the run times.** A run may print `run failed` for one case; the others continue.
   ```bash
   SCALE=0.01 REPS=1 ./step0.sh run
   ```
   ```bash
   ./step0.sh summary
   ```
   Then edit the ncounts in `CASES` at the top of `step0.sh` so that mode a takes about 30–120 s per case. Delete
   `step0-work/runs` before the real run: the CSV is appended to, and the binaries are reused.
5. **Real run and summary:**
   ```bash
   ./step0.sh run
   ```
   ```bash
   ./step0.sh summary
   ```
   Results are in `step0-work/runs/results.csv`, and the GPU and compiler versions are in `step0-work/runs/gpu.txt`.
   Each case's run log and output folder are kept under `step0-work/runs/<instr>/<mode>/`.

**Settings (environment variables):**
- `WORK`: work folder (default `./step0-work`).
- `ENVNAME`: env name.
- `GL`: batch size for modes b–d.
- `KBREAKS`: list of N for mode d.
- `REPS`: repeats per case.
- `SEED`: RNG seed.
- `SCALE`: factor on every ncount.
- `CASES`: instrument list.
- `MCCODE_REF`: McCode commit to build. `MCCODE_SRC`: local McCode checkout.
- `OPENACC=`: a CPU dry run, without a GPU. In that case modes c and d fall back to the default loop.

## Result: GH200, December 2026

Run on a GH200 480GB with NVHPC 26.1, McCode `8fdd1c191` plus the patches in this folder, seed 1000, in two rounds:
- **Round 1:** modes a–d, `SCALE=1 REPS=3`.
- **Round 2:** modes e, f and g, `REPS=1`, with a new rep of c as a control. The control reproduced round 1 within
  0.5 %. templateNMX was left out of f and g: its only SPLIT is `SPLIT REPS` with `REPS=1`.

Raw data is in [results-gh200/](results-gh200/): `results.csv` (every run), `fom.csv` (best rep per case and mode)
and `gpu.txt`.

**Measure.** `./step0.sh summary` reports FOM = (I/ERR)² / t for each case's `%Test` monitor, against mode a. Time
alone misleads on SPLIT instruments, because today's FUNNEL SPLIT (modes c, d, e) doesn't honour `SPLIT N`. It fills
the buffer with copies instead, so the event count and statistics differ from mode a. Exact SPLIT (modes f and g)
reproduces mode a's statistics, so for f and g the FOM ratio equals the time ratio.

**Caveat on c, d and e with SPLIT.** With SPLIT, the reported ERR underestimates the real run-to-run scatter, because
copies of one ray are correlated. It does so equally in modes a, f and g, but more with FUNNEL's own SPLIT (see
[../FUNNEL-SPLIT.md](../FUNNEL-SPLIT.md#checked-on-cpu)). So the FOM of c, d and e on SPLIT instruments is too
optimistic: by about 0.45× on BNL_H8, from CPU seed scans. The g result confirms this. Round 1 had BNL_H8's FUNNEL at
1.6× FOM; corrected it is about 0.7×. Mode e's 15.8× corrects to about 7×, and g measures a fair 6.8×.

FOM against mode a. For f and g this equals the speedup.

| Instrument | a (s) | b | c FUNNEL | d1 | d3 | d10 | e (c + atomic) | e1 | f (exact SPLIT) | f1 | **g (exact + atomic)** | g1 |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| ILL_H22 (no SPLIT) | 219.7 | 1.96 | 3.27 | **5.27** | 4.54 | 2.83 | 3.22 | 5.25 | 3.26 | 5.25 | 3.22 | 5.25 |
| PSI_DMC | 264.7 | 0.82 | 0.10* | 0.10* | 0.10* | 0.10* | 0.44* | 0.47* | 1.84 | 1.67 | **2.72** | 2.39 |
| BNL_H8 | 99.2 | 0.69 | 1.60* | 1.55* | 1.57* | 1.59* | 15.8* | 12.7* | 0.58 | 0.57 | **6.79** | 5.51 |
| Test_SX 1–3 (`SPLITS` 1/5/10) | 3.9–29.4 | 0.37–0.57 | 0.19–0.40* | = c | = c | = c | 0.23–0.48* | = e | 0.19–0.61 | = f | 0.20–0.63 | = g |
| Test_SX 4–6 (`order=1`) | 1.2–5.2 | 1.08–1.28 | 0.14–0.32* | = c | = c | = c | 0.37–0.82* | 0.35–0.79* | 0.30–0.76 | 0.29–0.68 | 0.54–1.13 | 0.67–0.96 |
| templateNMX (`SPLIT 1`) | 261.7 | 0.71 | 0.69 | 0.69 | 0.69 | 0.69 | 0.69 | 0.69 | – | – | – | – |
| Tomography | 1.25 | 0.74 | 0.66 | 0.59 | 0.65 | 0.66 | 0.60 | 0.54 | 0.60 | 0.54 | 0.60 | 0.54 |
| mini | 0.49 | 0.96 | 0.19 | 0.16 | 0.18 | 0.19 | 0.17 | 0.16 | 0.18 | 0.16 | 0.18 | 0.16 |

\* FUNNEL's own SPLIT: the statistics differ from mode a, and the FOM is too optimistic (see the caveat above).

**Exact SPLIT is correct on GPU.** For every SPLIT case, f and g reproduce mode a's detector event count to four
digits, and the intensity within 1.2σ. f and g give identical values, even though atomic compaction leaves the rays
in a different order every run: each copy's seed comes from its own ray, not from its slot in the buffer.

**Reading it:**
- **Atomic compaction is the biggest single fix.** Today's `sort_absorb_last` uses 1024 threads, each working through
  about 1000 rays one at a time. It took about 90 % of FUNNEL's time on BNL_H8 and 80 % on PSI_DMC. One thread per
  ray with `#pragma acc atomic capture` removes that: from f to g, BNL_H8 goes from 0.58× to 6.8×, PSI_DMC from
  1.8× to 2.7×.
- **Exact SPLIT plus atomic compaction (g) gives the first fair speedups on SPLIT instruments**: 6.8× on BNL_H8
  and 2.7× on PSI_DMC, with mode a's statistics.
- **One kernel per component pays off only on long instruments without SPLIT.** ILL_H22 gains 1.6× over plain
  FUNNEL (5.3× over a). On PSI_DMC and BNL_H8 it costs 12–19 % (g1 against g), and d10 on ILL_H22 is slower than
  no breaks at all.
- **Launch size alone (b) is not the fix.** It doubles ILL_H22's speed but slows down PSI_DMC, BNL_H8, templateNMX
  and Test_SX 1–3.
- **Single_crystal is slow in the batched loop, for reasons unrelated to compaction or kernel size** (followed up in
  [Single_crystal in the batched loop](#single_crystal-in-the-batched-loop)). Test_SX
  `order=0` stays 3–3.6× slower than mode a in every FUNNEL mode, and templateNMX 1.45× slower. Test_SX
  `order=1` breaks even with g at `SPLITS` 5 and 10. Not yet understood.
- **Very short runs** (Tomography, mini, under 1.3 s in mode a) show only FUNNEL's fixed cost of about 2 s.

## Single_crystal in the batched loop

Round 2 left Single_crystal slow in every FUNNEL mode: Test_SX `order=0` 3–3.6× and templateNMX 1.45× slower than mode
a. Two follow-up tests on the same GH200 checked two suspects. Their raw data is in
[results-gh200/reservoir/](results-gh200/reservoir/) and [results-gh200/gl1e7/](results-gh200/gl1e7/).

**1. The per-thread reflection list.** These runs use the reservoir-draw Single_crystal from
`single-crystal-reservoir-selection` ([`reservoir/`](reservoir/Single_crystal.comp)), batches of 1e6. Time with the
library component → with the reservoir component:

| Case | a | c | e | g |
|---|---|---|---|---|
| templateNMX | 261.7 → 233.6 s | 381.7 → 319.9 s | 379.7 → 317.5 s | – → 317.7 s |
| Test_SX 1 (`order=0`, `SPLITS=1`) | 3.88 → 4.00 s | 13.64 → 13.33 s | 11.57 → 11.09 s | 11.83 → 11.35 s |
| Test_SX 3 (`order=0`, `SPLITS=10`) | 29.37 → 29.07 s | | | 104.7 → 100.9 s |
| Test_SX 4–6 (`order=1`) | about equal | about equal | about equal | ±20 %, both ways |

The reservoir draw saves 11–16 % on templateNMX in every loop, and about 3 % on Test_SX. It isn't what makes the
batched loop slow.

**2. Batch size.** These runs use the library component, with batches of 1e7 instead of 1e6:

| Case | a | b 1e6 → **1e7** | c 1e6 → **1e7** | g 1e6 → **1e7** |
|---|---|---|---|---|
| Test_SX 1 (`order=0`, `SPLITS=1`) | 3.9–4.1 s | 10.4 → **5.1 s** | 13.6 → **9.2 s** | 11.8 → **7.3 s** |
| Test_SX 2 (`SPLITS=5`) | 15.2–15.3 s | 28.8 → **18.2 s** | | 53.0 → **28.2 s** |
| Test_SX 3 (`SPLITS=10`) | 29.4 s | 51.7 → **34.6 s** | | 104.7 → **54.5 s** |
| Test_SX 4–6 (`order=1`) | 1.2–5.2 s | 0.9–4.8 → 1.2–5.2 s | 3.7 → 4.1–4.7 s | 2.2–4.6 → 2.2–5.2 s |
| templateNMX | 261.7–262.0 s | 370.2 → **287.1 s** | 381.7 → **372.1 s** | – → **369.0 s** |

**What it shows:**
- **Batches of 1e6 are too small for Single_crystal.** Each batch waits for its slowest rays: with `order=0`, some
  scatter many times inside the crystal. In one large launch, the GPU fills idle multiprocessors with new rays while
  those finish. At 1e7, the default loop in batches (b) comes within 10–25 % of mode a on both instruments.
- **FUNNEL still has an extra cost with Single_crystal.** At 1e7, Test_SX `order=0` in g is still 1.8× slower than
  mode a, and templateNMX in c and g 1.4× slower, almost unchanged from 1e6. Compaction, kernel size and batch size
  don't explain this, and neither does the ray-state round trip (test 3).
- **The best batch size depends on the instrument.** Test_SX `order=1` is as fast or faster with 1e6, and FUNNEL's
  fixed cost grows with the buffer. A buffer mode needs an adaptive or per-instrument batch size, not a single
  default.

**3. The ray-state round trip (mode h).** Mode g with each ray held in a thread-local copy during a kernel, batches of
1e6. Results are identical to g in every case.

| Instrument | g | **h** | Change | h against mode a (FOM) |
|---|---:|---:|---:|---:|
| BNL_H8 | 14.6 s | **11.1 s** | −24 % | **8.92** (g: 6.79) |
| PSI_DMC | 97.5 s | **86.7 s** | −11 % | **3.05** (g: 2.72) |
| ILL_H22 (no SPLIT) | 68.2 s | 68.9 s | +1 % | 3.19 |
| Test_SX 1–3 (`order=0`) | 11.8 / 53.0 / 104.7 s | 11.3 / 50.7 / 100.2 s | −2 to −5 % | 0.21–0.65 |
| Test_SX 4–6 (`order=1`) | 2.20 / 3.00 / 4.63 s | 1.57 / 2.87 / 4.53 s | −29 / −4 / −2 % | 0.75 / 1.07 / 1.15 |
| templateNMX (against c) | 381.7 s | 372.0 s | −2.5 % | 0.70 |
| mini | 2.72 s | 2.14 s | −21 % | 0.23 |
| Tomography | 2.07 s | 2.04 s | −1 % | 0.61 |

- **The local copy is a clear gain on SPLIT instruments** and is nowhere slower. With it, BNL_H8 runs 8.9× faster
  than mode a, and PSI_DMC 3.05×, with the same statistics.
- **It isn't the Single_crystal cost:** 2–5 % with `order=0`, 2.5 % on templateNMX.
- **Not tested with kernel breaks** in this run; mode h1 does that (test 5).

**4. Profiling and a register cap.** nsys and ncu on Test_SX, default loop against FUNNEL with one kernel per component, both in batches
of 1e6: [Single_crystal/](../Single_crystal/README.md). The Single_crystal kernel takes the same time in both. With
`order=0` only 2–3 of 32 threads per warp are active, because a few rays keep scattering while the rest are done, and
223–254 registers per thread cap occupancy at 12.5 %. So the cost is warp divergence in a batched launch, not FUNNEL.
Capping registers at 128 makes Test_SX 14–25 % faster with `order=0` and up to 45 % with `order=1` in the default loop.

**5. Register cap on all instruments, and the local copy with kernel breaks (modes a128, h128, h1).** One rep each,
batches of 1e6 in FUNNEL. Results are identical to a, h and h in every case. Time, and FOM against mode a:

| Instrument | a | **a128** | h | **h128** | g1 | **h1** |
|---|---:|---:|---:|---:|---:|---:|
| BNL_H8 | 99.2 s | **81.4 s** (1.22) | 11.1 s (8.92) | **10.5 s (9.42)** | 18.0 s (5.51) | **23.4 s** (4.25) |
| PSI_DMC | 264.7 s | **220.9 s** (1.20) | 86.7 s (3.05) | **76.0 s (3.48)** | 110.5 s (2.39) | **123.6 s** (2.14) |
| ILL_H22 (no SPLIT) | 219.7 s | **195.0 s** (1.13) | 68.9 s (3.19) | **76.6 s** (2.87) | 41.9 s (5.25) | **80.3 s** (2.74) |
| templateNMX | 261.7 s | **136.3 s (1.92)** | 372.0 s (0.70) | **199.4 s** (1.31) | – | **371.6 s** (0.70) |
| Test_SX 1–3 (`order=0`) | 3.9 / 15.2 / 29.4 s | **3.3 / 11.5 / 21.9 s** | 11.3 / 50.7 / 100.2 s | **10.9 / 48.9 / 96.8 s** | 11.8 / 53.0 / 104.6 s | **12.0 / 52.4 / 103.6 s** |
| Test_SX 4–6 (`order=1`) | 1.18 / 3.07 / 5.22 s | **0.69 / 2.52 / 4.24 s** | 1.57 / 2.87 / 4.53 s | **1.51 / 2.60 / 3.96 s** | 1.76 / 3.38 / 5.41 s | **1.89 / 4.08 / 6.79 s** |
| Tomography | 1.25 s | **1.16 s** | 2.04 s | **1.50 s** | 2.33 s | **2.31 s** |
| mini | 0.49 s | **0.65 s** | 2.14 s | **2.16 s** | 3.13 s | **3.22 s** |

- **The register cap helps the default loop almost everywhere:** 7–48 % less time, 1.92× on templateNMX. Only mini,
  a half-second case, is slower (+33 %). It is a compiler flag, so it is a candidate for the default OpenACC flags,
  after checking more instruments.
- **In FUNNEL the cap mostly helps too:** templateNMX −46 %, Tomography −26 %, PSI_DMC −12 %, BNL_H8 −5 %. ILL_H22
  is 11 % slower.
- **Against a capped default loop, the FUNNEL gains shrink a little:** BNL_H8 7.7× (h128 against a128), ILL_H22 4.7×
  (g1), PSI_DMC 2.9× (h128). Single_crystal instruments stay slower in FUNNEL (0.16–1.07).
- **The local copy and one kernel per component don't combine.** h1 is slower than g1 on every SPLIT instrument and
  on ILL_H22, which drops from 41.9 s to 80.3 s. Most likely each kernel copies the whole ray in and out, so with one
  kernel per component the copy is paid at every component. Where kernel breaks are used, the local copy should be
  off, or copy only the fields the kernel uses.
- One rep per mode, so differences of a few percent are within noise.

## Checks

- On macOS arm64 CPU (clang), PSI_DMC and Test_SX (`SPLITS=5`) gave identical results, on every monitor line, for
  FUNNEL, FUNNEL + `FUNNEL_KBREAK=3` and FUNNEL + `FUNNEL_KBREAK=1`.
- On the GH200 runs above, c, d1, d3 and d10 gave identical monitor values per case, so the kernel breaks don't
  change results. f, f1, g, g1, h, h1, a128 and h128 did too. ILL_H22, templateNMX, Tomography and mini gave identical values in every mode.
