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

The instruments are ILL_H22, PSI_DMC, Test_SX (all six `%Test` cases), Tomography, mini, templateNMX and BNL_H8.

[`kbreak.patch`](kbreak.patch) adds the mode-d kernel breaks to `cogen_rt_funnel()`. It does nothing unless
`-DFUNNEL_KBREAK=N` is set, so modes a–c run today's code unchanged.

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

## Reading the result

The test monitor value on each row (from the `%Test` line) is a sanity check. Within a case it should agree between
modes, within error bars.

- **b ≈ 2× over a:** launch size is the effect. Stop, and give `gpu_innerloop` a sensible default.
- **d clearly beats b and c:** smaller kernels pay off, so build MULTIKERNEL ([../RECIPE.md](../RECIPE.md)).
- **Neither:** the struct-of-arrays layout was the ingredient. Rethink before building.

## Already checked

The following was checked on macOS arm64 CPU, with McCode `main` plus `kbreak.patch` built with clang:
- PSI_DMC and Test_SX (`SPLITS=5`) give identical results, on every monitor line, for FUNNEL, FUNNEL +
  `FUNNEL_KBREAK=3` and FUNNEL + `FUNNEL_KBREAK=1`;
- `step0.sh run` and `summary` complete as a CPU dry run (`OPENACC=`).

**Not yet checked:**
- any nvc/GPU build;
- `step0.sh setup` (not run here).
