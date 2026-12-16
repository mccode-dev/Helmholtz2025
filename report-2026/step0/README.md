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

Run on a GH200 480GB with NVHPC 26.1, McCode `8fdd1c191` + `kbreak.patch`, `SCALE=1 REPS=3`, seed 1000. The raw data
is in [results-gh200/](results-gh200/): `results.csv` (all 216 runs), `fom.csv` (best rep per case and mode) and
`gpu.txt`.

**Time alone is the wrong measure when an instrument has SPLITs.** FUNNEL's SPLIT doesn't honour `SPLIT N`: it fills
the batch buffer with copies of the surviving rays. So the number of events reaching a detector, and the statistics,
differ from mode a. `./step0.sh summary` therefore also reports FOM = (I/ERR)² / t for each case's `%Test` monitor.
For runs with the same statistics, FOM and time give the same ratio.

FOM against mode a, best of 3 reps:

| Instrument | a (s) | b | c FUNNEL | d1 | d3 | d10 | Note |
|---|---:|---:|---:|---:|---:|---:|---|
| ILL_H22 | 219.7 | 1.96 | 3.27 | **5.27** | 4.54 | 2.83 | no SPLIT: same statistics in every mode |
| PSI_DMC | 264.7 | 0.82 | **0.10** | 0.10 | 0.10 | 0.10 | c runs 3.6× faster, but N drops from 1.95e8 to 5.3e6 |
| BNL_H8 | 99.2 | 0.69 | 1.60 | 1.55 | 1.57 | 1.59 | same time as a; FUNNEL's SPLIT gives N 3.9e7 vs 2.6e7 |
| Test_SX 1–3 (`SPLITS` 1/5/10) | 3.9–29.4 | 0.37–0.57 | 0.19–0.40 | = c | = c | = c | FUNNEL ignores `SPLITS`: identical output for all three |
| Test_SX 4–6 (`order=1`) | 1.2–5.2 | 1.08–1.28 | 0.14–0.32 | = c | = c | = c | |
| templateNMX | 261.7 | 0.71 | 0.69 | 0.69 | 0.69 | 0.69 | |
| Tomography | 1.25 | 0.74 | 0.66 | 0.59 | 0.65 | 0.66 | too short: FUNNEL costs ~2 s per run |
| mini | 0.49 | 0.96 | 0.19 | 0.16 | 0.18 | 0.19 | too short |

**Reading it:**
- **Launch size alone (b) is not the fix.** It doubles the speed of ILL_H22, but slows down PSI_DMC, BNL_H8,
  templateNMX and Test_SX 1–3. No single `gpu_innerloop` default helps everywhere.
- **Kernel size pays off on long instruments with cheap components.** On ILL_H22 (108 components, mostly guide
  segments), one kernel per component (d1) gives 1.6× over FUNNEL and 5.3× over a. The trend isn't monotonic:
  d10 is slower than one kernel (c), so where the breaks fall interacts with nvc's code generation. One kernel per
  component is the best rule measured.
- **FUNNEL's apparent gains on SPLIT instruments come from its different SPLIT.** On PSI_DMC it is 3.6× faster
  but 10× worse in FOM. Test_SX is slower even at `SPLITS=1`, where no splitting happens: `sort_absorb_last` runs
  at every SPLIT with only 1024 device threads (`mccode-r.c:5130`; likely cause, not profiled).
- **Instruments dominated by one expensive sample** (templateNMX, PSI_DMC, Test_SX) gain nothing from batching or
  from kernel breaks.

By the decision rule in [RECIPE.md](../RECIPE.md#0-before-writing-any-code-measure), d beats b and c, so MULTIKERNEL
is worth building, but for long instruments rather than as a general speedup. Its exact `SPLIT N` keeps the
statistics identical to mode a, which is what makes its time comparisons valid.

## Checks

- On macOS arm64 CPU (clang), PSI_DMC and Test_SX (`SPLITS=5`) gave identical results, on every monitor line, for
  FUNNEL, FUNNEL + `FUNNEL_KBREAK=3` and FUNNEL + `FUNNEL_KBREAK=1`.
- On the GH200 run above, all FUNNEL modes (c, d1, d3, d10) gave identical monitor values per case, so the kernel
  breaks don't change results. ILL_H22, templateNMX, Tomography and mini gave identical values in every mode.
