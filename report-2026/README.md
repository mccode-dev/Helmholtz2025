# Helmholtz GPU Hackathon 2025: what happened to the branches, and how to bring it back

*McStas / McXtrace · FZ Jülich, April 2025 · branch review December 2026*

**In short.** The REF/SOA speedup table and the "116%" claim were measured on
[`hackathon25-multiparticle_trace`](https://github.com/mccode-dev/McCode/tree/hackathon25-multiparticle_trace)
at commit [`5429f2dd0`](https://github.com/mccode-dev/McCode/commit/5429f2dd0) (11 Apr 2025). That build:

- traced a persistent batch of particles in a struct-of-arrays (SoA) layout;
- started a new GPU kernel every 3 components;
- had JUMP, GROUP, SPLIT, the per-ray `while` loop and uservars switched off.

The April 2025 conclusions note credits the ~2× "mostly [to] propagation of bunches / inner loop launches", and records that
the SoA hypothesis was falsified. All the branches were prototypes, and none of their GPU work is on `main` today.
The [recipe](#recipe-a-third-trace-loop--dmultikerneln) below brings the idea back as a third TRACE loop, `-DMULTIKERNEL=N`.
That loop keeps JUMP, GROUP, WHEN and SPLIT, and is designed to give each ray the same result as the default loop.

**Re-measured in December 2026** ([step 0](#step-0-re-measured-on-gh200-december-2026)) on today's code, comparing
statistical efficiency rather than time alone. Fair speedups over the default loop, with the same statistics:
- **ILL_H22, 5.3×:** FUNNEL with one kernel per component.
- **BNL_H8, 8.9×, and PSI_DMC, 3.05×:** FUNNEL with exact `SPLIT N`, atomic compaction and each ray in a thread-local
  copy during a kernel, all prototyped as patches.
- **A register cap of 128** speeds up both loops on most instruments (templateNMX 1.92× in the default loop). Against
  a capped default loop, the gains above become 7.7× (BNL_H8), 4.7× (ILL_H22) and 2.9× (PSI_DMC).

The hackathon's PSI_DMC 3.61× is most likely an artefact of splitting less: today's FUNNEL reproduces that time ratio,
while being 10× worse in statistics per second.

| | |
|---|---|
| Prototype branches | 8, with 118 unique non-merge commits |
| Best case, 2025 table | PSI_DMC 3.61× on GH200, time only |
| Worst case, 2025 table | Test_SX cases 1–3, 0.32× |
| Best cases, re-measured 2026 | BNL_H8 8.9× (exact SPLIT + atomic compaction + local ray copy), ILL_H22 5.3× (kernel per component); same statistics |
| On `main` today | none of it |

Contents: [Timeline](#timeline) · [Branches](#what-each-branch-holds) · [The results build](#the-results-build) ·
[Step 0, 2026](#step-0-re-measured-on-gh200-december-2026) · [What worked](#what-worked-and-what-didnt) · [Recipe](RECIPE.md) ·
[Open questions](#open-questions) · [All commits](#all-commits)

## Timeline

Each bar is one day with commits on that branch; its label gives the number of commits. A commit is shown on the
most specific branch that contains it. Commits up to 3 Apr and Tobias Weber's resolution work are shown on the
integration branch, where they arrived by PR. The on-site week (7–11 Apr) is worked out from the day-numbered slides.

```mermaid
gantt
    dateFormat YYYY-MM-DD
    axisFormat %d %b
    tickInterval 2day
    section On-site week
    Hackathon week 7-11 Apr :active, 2025-04-07, 5d
    section HH25
    7 commits :2025-04-01, 1d
    1 commit :2025-04-02, 1d
    4 commits :2025-04-08, 1d
    6 commits :2025-04-09, 1d
    8 commits :2025-04-10, 1d
    1 commit :2025-04-17, 1d
    section HH25-limit-device2host-transfers
    1 commit :2025-04-04, 1d
    7 commits :2025-04-09, 1d
    section HH25-sao
    37 commits :2025-04-09, 1d
    7 commits :2025-04-10, 1d
    section hk25-multiparticle_trace
    15 commits :2025-04-10, 1d
    6 commits :2025-04-11, 1d
    1 commit :2025-04-16, 1d
    results 5429f2dd0 :crit, milestone, 2025-04-11, 0d
    section hk25-replicas
    2 commits :2025-04-11, 1d
    section HH25-simple-speedup
    1 commit :2025-04-11, 1d
    2 commits :2025-04-13, 1d
    section HH25-replicas
    5 commits :2025-04-16, 1d
    5 commits :2025-04-17, 1d
    section HH25-post-count-comp-rands
    1 commit :2025-04-18, 1d
    1 commit :2025-04-21, 1d
```

HH25 = Helmholtz-hackathon-2025, hk25 = hackathon25.

How the branches connect: [`Helmholtz-hackathon-2025`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025) → [`Helmholtz-hackathon-2025-limit-device2host-transfers`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-limit-device2host-transfers)
(back in via [#1932](https://github.com/mccode-dev/McCode/pull/1932)) and [`Helmholtz-hackathon-2025-sao`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-sao)
([#1934](https://github.com/mccode-dev/McCode/pull/1934) in, [#1936](https://github.com/mccode-dev/McCode/pull/1936) out) →
[`hackathon25-multiparticle_trace`](https://github.com/mccode-dev/McCode/tree/hackathon25-multiparticle_trace) → [`hackathon25-replicas`](https://github.com/mccode-dev/McCode/tree/hackathon25-replicas). Branched straight off the integration branch:
[`Helmholtz-hackathon-2025-simple-speedup`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-simple-speedup), [`Helmholtz-hackathon-2025-replicas`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-replicas),
[`Helmholtz-hackathon-2025-post-count-comp-rands`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-post-count-comp-rands).

## What each branch holds

| Branch | When, who | What it tried | Outcome |
|---|---|---|---|
| [`Helmholtz-hackathon-2025`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025) | synced from main 18 Mar; work 1–17 Apr · Peter, Tobias | Integration branch. MULTIKERNEL prototype (one kernel per component), nvtx ranges, `--multikernel` in mcrun ([#1918](https://github.com/mccode-dev/McCode/pull/1918), [#1922](https://github.com/mccode-dev/McCode/pull/1922)). Tobias: Res_monitor/cov-lib race fixes and event output ([#1929](https://github.com/mccode-dev/McCode/pull/1929), [#1933](https://github.com/mccode-dev/McCode/pull/1933), [#1937](https://github.com/mccode-dev/McCode/pull/1937)). Last commit makes `gpu_innerloop` usable on CPU. | Prototype. MULTIKERNEL was used for profiling only, with no timings recorded. |
| [`Helmholtz-hackathon-2025-limit-device2host-transfers`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-limit-device2host-transfers) | 4–9 Apr · Peter | `NO_TRANSFORM_CHECKS` define; `acc update host` only for components named `*onitor`; skip copy-back of the instrument struct; MCPL_output fix. | No measurable difference (day 4: ILL_H5 1m58.8s vs 1m59.0s). Merged into the integration branch ([#1932](https://github.com/mccode-dev/McCode/pull/1932)). |
| [`Helmholtz-hackathon-2025-sao`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-sao) | 9–10 Apr · Mads, Emmanuel | Array-of-structs → struct-of-arrays in the code generator and runtime (`_class_particle_soa`, `soa_index`); RNG functions rewritten; mcMagnet removed; SPLIT suppressed. | Built and ran; on its own slightly slower (day 4). Merged into multiparticle_trace ([#1936](https://github.com/mccode-dev/McCode/pull/1936)). |
| [`hackathon25-multiparticle_trace`](https://github.com/mccode-dev/McCode/tree/hackathon25-multiparticle_trace) | 10–16 Apr · Mads, Peter | One parallel loop per component over the batch, then every 10, then every 3 components; per-ray while loop, JUMP and GROUP disabled. Peter made Monitor_nD, Guide_gravity, MCPL and Single_crystal (OFF removed) run on SoA, and set up the `JSCtest` example category. | **The results build** ([`5429f2dd0`](https://github.com/mccode-dev/McCode/commit/5429f2dd0)). |
| [`hackathon25-replicas`](https://github.com/mccode-dev/McCode/tree/hackathon25-replicas) | 11 Apr · José | `replicate()` to replace `sort_absorb_last` in FUNNEL: fill an absorbed neighbour with a copy at half weight, keeping its own randstate. | Does not compile as committed (`particles[i + 1] = particles[]`). Superseded by the next row. |
| [`Helmholtz-hackathon-2025-simple-speedup`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-simple-speedup) | 11–13 Apr · Mads, Peter | Off `main`, not the SoA branch. Uses the array-of-structs layout, with one particle buffer per batch and `raytrace()` wrapping one parallel loop over the batch, so JUMP and SPLIT still work. The commit message notes it could be cut into kernels wherever no JUMP or SPLIT crosses. | No numbers. This is the start of the post-hackathon "sketch algorithm" in the conclusions note, and the stepping stone to the recipe below. |
| [`Helmholtz-hackathon-2025-replicas`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-replicas) | 16–17 Apr · Peter | José's replica idea ported to the array-of-structs layout on the integration branch, in several variants (every other index, both ways, plain copy with randstate restore). | Numerical discrepancy on BNL_H8; dropped. |
| [`Helmholtz-hackathon-2025-post-count-comp-rands`](https://github.com/mccode-dev/McCode/tree/Helmholtz-hackathon-2025-post-count-comp-rands) | 18–21 Apr · Peter | Counts random-number calls per component (McStas and McXtrace). | Diagnostic only. In PSI_DMC only the source draws random numbers. |

## The results build

### How we know which build gave the numbers

- At 11:11 on 11 Apr, [`5429f2dd0`](https://github.com/mccode-dev/McCode/commit/5429f2dd0) moved exactly the six
  instruments in the table into a new `JSCtest` example category, so `mctest --instr=` could run them:
  ILL_H22, PSI_DMC, Test_SX, Tomography, mini and templateNMX.
- Test_SX at that commit has six `%Example` lines, which gives the table rows Test_SX, Test_SX_2 … _6.
- [`speedups.pdf`](../presentations/day5/speedups.pdf) was added at 08:30 on 12 Apr. The branch has no commits in
  between, and the code at its tip is the same as at [`5429f2dd0`](https://github.com/mccode-dev/McCode/commit/5429f2dd0). The last commit, [`dbf461ef9`](https://github.com/mccode-dev/McCode/commit/dbf461ef9), only moves the
  folders back.
- The final slide shows a BNL_H8 profile with many small kernels, which only this branch produces.
  `simple-speedup` uses a single kernel, and `hackathon25-replicas` branched before [`5429f2dd0`](https://github.com/mccode-dev/McCode/commit/5429f2dd0).

### Switched off in that build (`mcstas/src/cogen.c.in`)

- `keep_while = 0`: no `while(!ABSORBED)` loop, so each ray made a single pass and no JUMP back was possible
- `enable_jump = 0`, `enable_group = 0`
- `NOSPLIT` forced ([`eac3ff946`](https://github.com/mccode-dev/McCode/commit/eac3ff946)), so the Test_SX `SPLITS=5/10` cases ran without SPLIT
- uservars not initialised, MAGNET removed, OFF geometry removed from Single_crystal ([`f8cda3916`](https://github.com/mccode-dev/McCode/commit/f8cda3916))
- kernel break every 3 components, hardcoded (`kernel_number = 3`, [`b0093d749`](https://github.com/mccode-dev/McCode/commit/b0093d749))

### Speedup over REF, GH200 (run time in seconds)

| Instrument | REF | SOA | Speedup |
|---|---:|---:|---:|
| ILL_H22 | 228.15 | 98.16 | **2.32×** |
| PSI_DMC | 34.56 | 9.56 | **3.61×** |
| Test_SX | 34.47 | 105.39 | 0.32× |
| Test_SX_2 | 33.97 | 106.18 | 0.31× |
| Test_SX_3 | 33.98 | 104.16 | 0.33× |
| Test_SX_4 (`order=1`) | 9.81 | 6.33 | 1.54× |
| Test_SX_5 (`order=1`) | 9.94 | 6.04 | 1.64× |
| Test_SX_6 (`order=1`) | 9.95 | 6.05 | 1.64× |
| Tomography | 428.37 | 619.55 | 0.69× |
| templateNMX | 1690.99 | 1544.63 | 1.09× |
| mini | 3.07 | 4.88 | too short |

`speedups_localmods.key` (uncommitted; last-minute edits for the final presentation) adds a "SOA handheld"
column measured on a GeForce 1080 with a loop of 1e6: ILL_H22 1488.62 s, PSI_DMC 56 s, Test_SX_4 36.2 s, mini 7.3 s. Its REF column for the 1080 is empty.

**Not recorded anywhere:**
- which build REF was;
- the `--gpu_innerloop` used for each run;
- whether the SOA runs passed the `%Example` value checks.

On the day-4 slide, the one-kernel SoA run used 10k launches of 1e6 rays, against 5 launches of 2e9 for the reference.
Launch size, kernel splitting and layout are therefore confounded. The energy slide (6.5 kW → 3.0 kW) is the vendor
calculator fed with 2.2×, not a measurement.

The table compares run times only. The SOA build forced `NOSPLIT`, while PSI_DMC, Test_SX and BNL_H8 use SPLIT. So on
those instruments the two columns did not produce the same statistics, and the ratio is not a speedup (see step 0
below).

## Step 0: re-measured on GH200, December 2026

The recipe's step 0 separates the three changes on today's code (McCode `8fdd1c191`, NVHPC 26.1, GH200 480GB). It
uses the hackathon's six instruments plus BNL_H8, all `%Test` cases, and the same ncount and seed. Round 1 (modes
a–d) took the best of 3 reps. Round 2 (e–g) tested two prototypes that came out of round 1. Script, patches and raw
data: [step0/](step0/README.md).

The measure is FOM = (I/ERR)² / t on each case's `%Test` monitor, against mode a. Time alone misleads with SPLIT:
today's FUNNEL fills its buffer at a SPLIT instead of applying `SPLIT N`, so it delivers different statistics.

### Round 1: launch size and kernel size

| Instrument | b: default, batches of 1e6 | c: FUNNEL | d1: FUNNEL, kernel per component | d3 | d10 |
|---|---:|---:|---:|---:|---:|
| ILL_H22 (no SPLIT) | 1.96 | 3.27 | **5.27** | 4.54 | 2.83 |
| PSI_DMC | 0.82 | 0.10* | 0.10* | 0.10* | 0.10* |
| BNL_H8 | 0.69 | 1.60* (≈0.7) | 1.55* | 1.57* | 1.59* |
| Test_SX 1–3 | 0.37–0.57 | 0.19–0.40* | = c | = c | = c |
| Test_SX 4–6 (`order=1`) | 1.08–1.28 | 0.14–0.32* | = c | = c | = c |
| templateNMX | 0.71 | 0.69 | 0.69 | 0.69 | 0.69 |
| Tomography, mini (runs ≤1.3 s) | 0.74–0.96 | 0.19–0.66 | 0.16–0.59 | 0.18–0.65 | 0.19–0.66 |

\* FUNNEL's own SPLIT. Its statistics differ from mode a's, and the FOM is too optimistic: with SPLIT, the reported
ERR underestimates the real run-to-run scatter, and more so with FUNNEL's SPLIT than with the default loop's (see
[FUNNEL-SPLIT.md](FUNNEL-SPLIT.md#checked-on-cpu)). This report first gave BNL_H8's FUNNEL as 1.6×; corrected by
the scatter measured in CPU seed scans, it is about 0.7×.

**What it shows:**
- **Mode a reproduces the 2025 REF** on ILL_H22: 220 s against 228 s.
- **Smaller launches alone are not the fix.** They help ILL_H22 2×, but cost 20–60 % elsewhere.
- **Smaller kernels are the real gain, on long instruments.** ILL_H22 (108 components, mostly guide segments) gets
  1.6× from kernel breaks on top of FUNNEL. The best rule measured is one kernel per component; d10 is slower than
  no breaks at all.
- **FUNNEL reproduces the 2025 PSI_DMC time ratio (3.6×), but with 37× fewer detector events.** Combined with the
  forced `NOSPLIT` in the 2025 build, this makes "less splitting" the most likely source of the 2025 PSI_DMC and
  Test_SX ratios. This can't be proven, because the 2025 REF build is unknown.
- **Instruments dominated by one expensive sample** (templateNMX, PSI_DMC, Test_SX) gain nothing from batching or
  from kernel breaks.

### Round 2: compaction and exact SPLIT

Round 1 left FUNNEL with two problems on SPLIT instruments: wrong statistics, and a slow compaction (`sort_absorb_last`,
1024 threads each working through about 1000 rays one at a time). Two define-gated patches address them:
- `-DFUNNEL_ATOMIC` compacts with one thread per ray and `#pragma acc atomic capture`.
- `-DFUNNEL_EXACTSPLIT` makes exactly N copies of weight `p/N` at each SPLIT, in host-side rounds that fit the buffer
  ([FUNNEL-SPLIT.md](FUNNEL-SPLIT.md)).

| Instrument | c: FUNNEL | e: + atomic | f: + exact SPLIT | **g: + exact SPLIT + atomic** | g1: g + kernel per component |
|---|---:|---:|---:|---:|---:|
| ILL_H22 (no SPLIT) | 3.27 | 3.22 | 3.26 | 3.22 | **5.25** |
| PSI_DMC | 0.10* | 0.44* | 1.84 | **2.72** | 2.39 |
| BNL_H8 | 1.60* (≈0.7) | 15.8* (≈7) | 0.58 | **6.79** | 5.51 |
| Test_SX 1–3 (`order=0`) | 0.19–0.40* | 0.23–0.48* | 0.19–0.61 | 0.20–0.63 | 0.20–0.63 |
| Test_SX 4–6 (`order=1`) | 0.14–0.32* | 0.37–0.82* | 0.30–0.76 | 0.54–1.13 | 0.67–0.96 |

FOM against mode a. Unstarred values have mode a's statistics, so they equal the speedup. templateNMX (`SPLIT 1`) was
left out of f and g; e gave no gain there.

**What it shows:**
- **Exact SPLIT is correct on GPU.** f and g reproduce mode a's detector event counts to four digits and its
  intensities within 1.2σ. They also give identical values to each other, so the result doesn't depend on the ray
  order that atomic compaction leaves behind.
- **The old compaction dominated FUNNEL on SPLIT instruments**: about 90 % of the time on BNL_H8 and 80 % on PSI_DMC.
  Atomic compaction removes it.
- **Together, exact SPLIT and atomic compaction give the first fair speedups on SPLIT instruments**: 6.8× on BNL_H8
  and 2.7× on PSI_DMC.
- **One kernel per component helps only without SPLIT.** It costs 12–19 % on PSI_DMC and BNL_H8, while ILL_H22 gains
  1.6×.
- **Single_crystal stays slow in the batched loop**: Test_SX `order=0` is 3–3.6× slower than mode a and templateNMX
  1.45× slower, in every FUNNEL mode. Neither compaction nor kernel size explains it.

**Follow-up on Single_crystal** ([step0/](step0/README.md#single_crystal-in-the-batched-loop)):
- **The reservoir draw** from the `single-crystal-reservoir-selection` branch removes the per-thread reflection list.
  It saves 11–16 % on templateNMX in every loop, but isn't the cause.
- **Batches of 1e7 instead of 1e6** halve the slowdown with `order=0`: the default loop in batches comes within
  10–25 % of mode a, and g on Test_SX goes from 3.5× to 1.8× slower. Small batches wait for their slowest,
  many-times-scattered rays.
- **FUNNEL keeps an extra cost**: 1.4× on templateNMX, almost unchanged at 1e7.
- **Profiling** ([Single_crystal/](Single_crystal/README.md)) finds the cause: warp divergence. With `order=0` only
  2–3 of 32 threads per warp are active, because a few rays keep scattering while the rest are done, and 223–254
  registers per thread cap occupancy at 12.5 %. The kernel takes the same time in FUNNEL and in the default loop at the
  same batch size; one large launch (mode a) hides the divergence better.
- **A register cap of 128** (`-gpu=maxregcount:128`) makes Test_SX 14–25 % faster with `order=0`, and the default
  loop up to 45 % faster with `order=1`, despite spills. Results are identical. On all instruments (step 0 modes a128,
  h128) it saves 7–48 % in the default loop, 1.92× on templateNMX, and is slower only on the half-second mini case.
  In FUNNEL it helps everywhere except ILL_H22 (+11 %).
- **Holding each ray in a thread-local copy** during a kernel, as the default loop does, saves only 2–5 % here. It is a
  clear gain on SPLIT instruments instead: BNL_H8 −24 % (8.9× over mode a), PSI_DMC −11 % (3.05×), and nowhere slower
  without kernel breaks. With one kernel per component (mode h1) it is slower everywhere; ILL_H22 drops from 5.3× to
  2.7×, likely because the whole ray is copied in and out of every kernel.

## What worked and what didn't

| Idea | Where | Evidence | Verdict |
|---|---|---|---|
| Profile the monolithic kernel (nsys, ncu) | days 2–3 | 255 registers/thread, 12.5% theoretical occupancy (Test_SX); PSI_source 122 registers, 25% | **Worked**: the right diagnosis |
| One kernel per component (MULTIKERNEL) | integration branch, 1 Apr | Made profiling inside the instrument possible; no timings | Useful tool |
| Trim device↔host copies | limit-d2h | ILL_H5 1m58.8s vs 1m59.0s | No effect |
| Struct-of-arrays, still one kernel | sao | Day 4: slightly slower, though at a different launch size; "falsified" in the conclusions note | No effect |
| Batches of 1e6, kernel every 3 components, SoA | multiparticle_trace | 2.3× ILL_H22, 3.6× PSI_DMC, 1.6× Test_SX `order=1`; 0.3× Test_SX `order=0`, 0.7× Tomography (time only) | **Worked on ILL_H22**; SPLIT-instrument ratios likely from `NOSPLIT` (step 0) |
| Rewrite the FUNNEL sort (readability, thrust) | José, Greg | "No measurable diff. yet" (day 4) | No effect |
| Replicas in place of `sort_absorb_last` | both replicas branches | Discrepancy on BNL_H8 | Failed |
| Fix races in Res_monitor / cov-lib | Tobias | Deterministic resolution output, good speed | **Worked** (correctness) |
| Ask a chatbot for missing pragmas | Emmanuel | "Not so easy" | Failed |
| Count random calls per component | post-count | PSI_DMC: only the source draws random numbers | Diagnostic |

The diagnosis was solid: the monolithic `raytrace()` kernel is limited by register pressure. The 2025 result could not
tell whether the gain came from smaller launches or from smaller kernels. Step 0 settles it:
- smaller kernels pay off on long instruments without SPLIT;
- on SPLIT instruments, a fast compaction and an exact `SPLIT N` matter instead.

## Recipe: a third TRACE loop, `-DMULTIKERNEL=N`

The full porting guide is in **[RECIPE.md](RECIPE.md)**.

Follow-ups since step 0:
- [FUNNEL-SPLIT.md](FUNNEL-SPLIT.md) designs exact `SPLIT N` for FUNNEL. A prototype (`split.patch`) is measured in
  step 0's round 2.
- [step0/atomic.patch](step0/atomic.patch) replaces FUNNEL's compaction with an atomic one, also measured in round 2.
- [RECIPE.md §6](RECIPE.md#6-draft-idea-double-buffered-work-queue) records a **DRAFT** idea: a double-buffered work
  queue as the batched loop.

Today `cogen_raytrace()` writes `raytrace()` and `raytrace_all()` for the default mode, and `cogen_rt_funnel()` writes
`raytrace_all_funnel()` for `-DFUNNEL`. The third mode reuses the default mode's per-component blocks exactly as they
are generated. It moves the per-ray `while(!ABSORBED)` pass loop and each SPLIT loop out to the host, keeping the SPLIT
loop's per-ray state in buffers. It then puts a kernel boundary after every N components, including inside SPLIT
regions. Every block is already guarded by `if (!ABSORBED && _index == k)`, so each ray runs the same statements in the
same order on the same RNG stream. **Nothing is disabled:** JUMP, GROUP, WHEN, SPLIT, EXTEND, uservars,
NOACC components and `--trace` all keep working.

| Define | Loop | JUMP · GROUP · SPLIT |
|---|---|---|
| none | one kernel; one ray per thread runs the whole instrument | all, as specified |
| `-DFUNNEL` | batch of rays in a buffer; kernels split at SPLIT and at CPU/GPU changes; SPLIT compacts and duplicates | JUMP ignored; GROUP differs; SPLIT changes statistics |
| `-DMULTIKERNEL=N` | batch of rays in a buffer; pass loop and SPLIT loops on the host; a kernel every N components and at each SPLIT | all, with the same per-ray result as default (to be verified) |

**Where step 0 points.** All the fair gains measured so far came from FUNNEL plus four small changes:
- atomic compaction;
- exact `SPLIT N`;
- each ray in a thread-local copy during a kernel;
- optionally one kernel per component, for long instruments without SPLIT.

None of these needs JUMP, which only one McStas example uses, and the default loop stays as the fallback. The McCode
branch [`funnel-atomic-compaction`](https://github.com/mccode-dev/McCode/tree/funnel-atomic-compaction) puts all four into FUNNEL, the first three without a define
(CPU-checked, not yet run on GPU).

There is also no sign that MULTIKERNEL would be faster. FUNNEL with exact SPLIT and one kernel per component (g1)
already has its structure, and it gains only on long instruments without SPLIT. MULTIKERNEL would add JUMP support
and per-ray identity with the default loop, not speed. That makes "improve FUNNEL" the shorter path. Not decided.

## Open questions

- Which build REF was. Re-measuring in step 1 makes this moot.
- How to keep warps full in Single_crystal's multiple-scattering loop. A register cap of 128 helps, but FUNNEL is
  still 0.16–1.07× of the capped default loop there (FOM). One scattering event per launch, with compaction in between, is
  the design option ([Single_crystal/](Single_crystal/README.md#what-could-help)).
- Whether `-gpu=maxregcount:128` should become a default OpenACC flag, and whether a per-instrument choice is needed.
- How to keep the thread-local ray copy's gain with kernel breaks: copy only the fields a kernel uses, or turn the
  copy off with `FUNNEL_KBREAK`.
- Why one kernel per component costs 12–19 % on SPLIT instruments.
- Why ILL_H22 at d10 is slower than with no kernel breaks. Register pressure or spills in 10-component kernels is a
  guess; `-gpu=ptxinfo` would show it.
- A default batch size for buffer modes. `gpu_innerloop` defaults to INT_MAX, which is far too large to allocate for
  FUNNEL or MULTIKERNEL; the hackathon used 1e6. Step 0 shows that the best size depends on the instrument: 1e7 halves
  Single_crystal's `order=0` slowdown, while `order=1` is as fast or faster at 1e6. So it should be adaptive or set per
  instrument.
- Launch overhead for large SPLIT counts. SPLIT 100 means 100 host iterations, each launching the region's kernels
  plus 3 small ones. If that dominates, merge the *begin* and *next* kernels into the region's first and last
  kernels.
- Per-ray identity with the default mode is a design claim until step 7 has been run. MSVC, Linux and nvc are all
  untested.

Sources: the eight branches on mccode-dev/McCode; `presentations/` in this repo, including the day-2 to day-5 slides,
`kernel-layouts`, and the uncommitted `conclusions/hackathon.pages` (18 Apr 2025) and `day5/speedups_localmods.key`
(last-minute edits for the final presentation).

## All commits

<details><summary>118 non-merge commits, by date</summary>

| Date | Commit | Branch | Author | Subject |
|---|---|---|---|---|
| 2025-04-01 | [`52cdb1295`](https://github.com/mccode-dev/McCode/commit/52cdb1295) | HH25 | Peter Willendrup | Temporarily comment any nvtxRange |
| 2025-04-01 | [`5e7206cb8`](https://github.com/mccode-dev/McCode/commit/5e7206cb8) | HH25 | Peter Willendrup | Move #include &lt;nvtx3/nvToolsExt.h> in specific context |
| 2025-04-01 | [`3b5d1b04f`](https://github.com/mccode-dev/McCode/commit/3b5d1b04f) | HH25 | Peter Willendrup | Corretly forward --multikernel |
| 2025-04-01 | [`973de7339`](https://github.com/mccode-dev/McCode/commit/973de7339) | HH25 | Peter Willendrup | Add --ptxas-options --verbose among default openacc flags |
| 2025-04-01 | [`efb7207f3`](https://github.com/mccode-dev/McCode/commit/efb7207f3) | HH25 | Peter Willendrup | Add nvtx around each kernel (and sort loop) in MULTIKERNEL |
| 2025-04-01 | [`4cb836307`](https://github.com/mccode-dev/McCode/commit/4cb836307) | HH25 | Peter Willendrup | Prototype for "multikernel" simulation flow: One kernel / component |
| 2025-04-01 | [`8ce0f226f`](https://github.com/mccode-dev/McCode/commit/8ce0f226f) | HH25 | Peter Willendrup | If -DNOSORTS we may now diable all cases of sort_absorb_last |
| 2025-04-02 | [`1788ab270`](https://github.com/mccode-dev/McCode/commit/1788ab270) | HH25 | Peter Willendrup | Clear out OPENACC defines around nvtxRange clauses (still commented) |
| 2025-04-04 | [`40f0cc5c5`](https://github.com/mccode-dev/McCode/commit/40f0cc5c5) | HH25-limit-device2host-transfers | Peter Willendrup | Add define to skip 'transform checks' |
| 2025-04-08 | [`3dc5e249e`](https://github.com/mccode-dev/McCode/commit/3dc5e249e) | HH25 | Tobias Weber | Res_monitor.comp: showing number of events |
| 2025-04-08 | [`198427e86`](https://github.com/mccode-dev/McCode/commit/198427e86) | HH25 | Tobias Weber | Res_monitor.comp: fixed race condition |
| 2025-04-08 | [`bd8a35163`](https://github.com/mccode-dev/McCode/commit/bd8a35163) | HH25 | Tobias Weber | cov-lib: a) changed linked list to arrays; b) added checks |
| 2025-04-08 | [`98bddabfe`](https://github.com/mccode-dev/McCode/commit/98bddabfe) | HH25 | Tobias Weber | Update cov-lib.h |
| 2025-04-09 | [`4cc6a2d32`](https://github.com/mccode-dev/McCode/commit/4cc6a2d32) | HH25 | Tobias Weber | cov.py: cosmetic change |
| 2025-04-09 | [`d0bf42e39`](https://github.com/mccode-dev/McCode/commit/d0bf42e39) | HH25 | Tobias Weber | Res_monitor.comp: outputting events |
| 2025-04-09 | [`1cc7da91c`](https://github.com/mccode-dev/McCode/commit/1cc7da91c) | HH25 | Tobias Weber | cov-lib.c: outputting events |
| 2025-04-09 | [`c51760942`](https://github.com/mccode-dev/McCode/commit/c51760942) | HH25 | Tobias Weber | cov-lib.h: outputting events |
| 2025-04-09 | [`0ba0130c5`](https://github.com/mccode-dev/McCode/commit/0ba0130c5) | HH25 | Tobias Weber | Res_monitor.comp: added event index, comparing results |
| 2025-04-09 | [`796558b47`](https://github.com/mccode-dev/McCode/commit/796558b47) | HH25 | Tobias Weber | cov-lib: comparing results |
| 2025-04-09 | [`b7be4ed92`](https://github.com/mccode-dev/McCode/commit/b7be4ed92) | HH25-limit-device2host-transfers | Peter Willendrup | Add MCPL_output |
| 2025-04-09 | [`dafa29b5e`](https://github.com/mccode-dev/McCode/commit/dafa29b5e) | HH25-limit-device2host-transfers | Peter Willendrup | Add status message for identified monitors |
| 2025-04-09 | [`07bfd5bbc`](https://github.com/mccode-dev/McCode/commit/07bfd5bbc) | HH25-limit-device2host-transfers | Peter Willendrup | Use strstr and negate logic |
| 2025-04-09 | [`dd1c16a17`](https://github.com/mccode-dev/McCode/commit/dd1c16a17) | HH25-limit-device2host-transfers | Peter Willendrup | Fix typos |
| 2025-04-09 | [`c1eacc429`](https://github.com/mccode-dev/McCode/commit/c1eacc429) | HH25-limit-device2host-transfers | Peter Willendrup | Add some debugging output for cogen |
| 2025-04-09 | [`6d8d4956f`](https://github.com/mccode-dev/McCode/commit/6d8d4956f) | HH25-limit-device2host-transfers | Peter Willendrup | Experiment: suppress copy-back of instrument struct |
| 2025-04-09 | [`497fe3673`](https://github.com/mccode-dev/McCode/commit/497fe3673) | HH25-limit-device2host-transfers | Peter Willendrup | Hack: Only update to host if from an 'onitor' |
| 2025-04-09 | [`048e3e45b`](https://github.com/mccode-dev/McCode/commit/048e3e45b) | HH25-sao | mads-bertelsen | Free seperately for xray and neutron |
| 2025-04-09 | [`5b1bfc0b9`](https://github.com/mccode-dev/McCode/commit/5b1bfc0b9) | HH25-sao | mads-bertelsen | Update of free in the buffer of funnel |
| 2025-04-09 | [`a37b1c187`](https://github.com/mccode-dev/McCode/commit/a37b1c187) | HH25-sao | mads-bertelsen | Updates to cogen with pragmas, free function changed. |
| 2025-04-09 | [`abae99f5c`](https://github.com/mccode-dev/McCode/commit/abae99f5c) | HH25-sao | Emmanuel FARHI | SOA: fix gravitation OFF for X |
| 2025-04-09 | [`1d43ecf68`](https://github.com/mccode-dev/McCode/commit/1d43ecf68) | HH25-sao | Emmanuel FARHI | SOA: first running version |
| 2025-04-09 | [`ff9b184ab`](https://github.com/mccode-dev/McCode/commit/ff9b184ab) | HH25-sao | mads-bertelsen | Removal of mcMagnet features and get mcgravitation back to an array |
| 2025-04-09 | [`11b3d5d1d`](https://github.com/mccode-dev/McCode/commit/11b3d5d1d) | HH25-sao | mads-bertelsen | Removed mcmagnet stuff from PROP algorithms |
| 2025-04-09 | [`ad674843b`](https://github.com/mccode-dev/McCode/commit/ad674843b) | HH25-sao | mads-bertelsen | Removed MAGNET_OFF macro from ABSORB0 |
| 2025-04-09 | [`164fc5d61`](https://github.com/mccode-dev/McCode/commit/164fc5d61) | HH25-sao | mads-bertelsen | initialize some memory for the random state in main |
| 2025-04-09 | [`2537d5311`](https://github.com/mccode-dev/McCode/commit/2537d5311) | HH25-sao | Emmanuel FARHI | SOA: fix set random seed |
| 2025-04-09 | [`1e0d586ed`](https://github.com/mccode-dev/McCode/commit/1e0d586ed) | HH25-sao | mads-bertelsen | Moved typedefs back where they belong |
| 2025-04-09 | [`fb8c12610`](https://github.com/mccode-dev/McCode/commit/fb8c12610) | HH25-sao | mads-bertelsen | Set the allocation of _particle_global_randnbuse_var to be later |
| 2025-04-09 | [`a4a3922d6`](https://github.com/mccode-dev/McCode/commit/a4a3922d6) | HH25-sao | mads-bertelsen | Trying to get srandom call in main to function by setting up the prerequesite memory struc |
| 2025-04-09 | [`6bae56c43`](https://github.com/mccode-dev/McCode/commit/6bae56c43) | HH25-sao | Emmanuel FARHI | SOA: fix in mcgetstate/mcsetstate |
| 2025-04-09 | [`9893eef71`](https://github.com/mccode-dev/McCode/commit/9893eef71) | HH25-sao | mads-bertelsen | using right signature of srandom call macro |
| 2025-04-09 | [`40e3ccb1f`](https://github.com/mccode-dev/McCode/commit/40e3ccb1f) | HH25-sao | mads-bertelsen | Fix of raytrace issues,  *_particles and soa_index |
| 2025-04-09 | [`737481ff7`](https://github.com/mccode-dev/McCode/commit/737481ff7) | HH25-sao | Emmanuel FARHI | SOA: fix randvec funcs |
| 2025-04-09 | [`2d6b09c01`](https://github.com/mccode-dev/McCode/commit/2d6b09c01) | HH25-sao | Emmanuel FARHI | SOA: fix setstate |
| 2025-04-09 | [`1d4ba1c43`](https://github.com/mccode-dev/McCode/commit/1d4ba1c43) | HH25-sao | mads-bertelsen | Updated mcstas-r.c with mcsetstate and mcgetstate |
| 2025-04-09 | [`83fd1a811`](https://github.com/mccode-dev/McCode/commit/83fd1a811) | HH25-sao | Emmanuel FARHI | SOA: fix class_particle decl |
| 2025-04-09 | [`1ef605c80`](https://github.com/mccode-dev/McCode/commit/1ef605c80) | HH25-sao | Emmanuel FARHI | SOA: random declarations fixed |
| 2025-04-09 | [`90762d0cb`](https://github.com/mccode-dev/McCode/commit/90762d0cb) | HH25-sao | mads-bertelsen | back to earlier format of randstate to implement kiss easier |
| 2025-04-09 | [`8c10dcbd4`](https://github.com/mccode-dev/McCode/commit/8c10dcbd4) | HH25-sao | Emmanuel FARHI | SOA fixes in rand funcs |
| 2025-04-09 | [`27245b3a2`](https://github.com/mccode-dev/McCode/commit/27245b3a2) | HH25-sao | mads-bertelsen | cogen changes |
| 2025-04-09 | [`dade17a22`](https://github.com/mccode-dev/McCode/commit/dade17a22) | HH25-sao | mads-bertelsen | Fixed allocation issue |
| 2025-04-09 | [`b70eee56a`](https://github.com/mccode-dev/McCode/commit/b70eee56a) | HH25-sao | mads-bertelsen | Emmanuels fixes |
| 2025-04-09 | [`cc66ec1dc`](https://github.com/mccode-dev/McCode/commit/cc66ec1dc) | HH25-sao | Emmanuel FARHI | SOA: sync with cogen/errors |
| 2025-04-09 | [`58f89a7da`](https://github.com/mccode-dev/McCode/commit/58f89a7da) | HH25-sao | mads-bertelsen | Fixed return |
| 2025-04-09 | [`3f3be438e`](https://github.com/mccode-dev/McCode/commit/3f3be438e) | HH25-sao | mads-bertelsen | Fixing further typos |
| 2025-04-09 | [`057e043ab`](https://github.com/mccode-dev/McCode/commit/057e043ab) | HH25-sao | mads-bertelsen | Builds McStas with fewer obvious errors. |
| 2025-04-09 | [`bba196e0e`](https://github.com/mccode-dev/McCode/commit/bba196e0e) | HH25-sao | mads-bertelsen | enough changes to build new mcstas |
| 2025-04-09 | [`bae9bc300`](https://github.com/mccode-dev/McCode/commit/bae9bc300) | HH25-sao | Emmanuel FARHI | mccode-r: update rand funcs with new SOA |
| 2025-04-09 | [`85257857e`](https://github.com/mccode-dev/McCode/commit/85257857e) | HH25-sao | mads-bertelsen | Continued work on aos to soa, now with normal raytrace_all included |
| 2025-04-09 | [`586b32f1d`](https://github.com/mccode-dev/McCode/commit/586b32f1d) | HH25-sao | Emmanuel FARHI | mccode-r: propagate new cogen with SOA |
| 2025-04-09 | [`dfc1ead84`](https://github.com/mccode-dev/McCode/commit/dfc1ead84) | HH25-sao | Emmanuel FARHI | mccode: update .h according to new cogen with struct-of-arrays (soa) |
| 2025-04-09 | [`a091cc4cf`](https://github.com/mccode-dev/McCode/commit/a091cc4cf) | HH25-sao | mads-bertelsen | Further updates for aos to soa |
| 2025-04-09 | [`8132fd3f4`](https://github.com/mccode-dev/McCode/commit/8132fd3f4) | HH25-sao | mads-bertelsen | Starting to change particle struct to soa from aos. |
| 2025-04-10 | [`94d1cd980`](https://github.com/mccode-dev/McCode/commit/94d1cd980) | HH25 | Tobias Weber | Res_monitor.comp: debug output |
| 2025-04-10 | [`8852e3c4e`](https://github.com/mccode-dev/McCode/commit/8852e3c4e) | HH25 | Tobias Weber | Update Single_crystal.comp |
| 2025-04-10 | [`2b01eadd3`](https://github.com/mccode-dev/McCode/commit/2b01eadd3) | HH25 | Tobias Weber | Update Single_crystal.comp |
| 2025-04-10 | [`89e48d72b`](https://github.com/mccode-dev/McCode/commit/89e48d72b) | HH25 | Tobias Weber | Update TOFRes_monitor.comp |
| 2025-04-10 | [`1c5092214`](https://github.com/mccode-dev/McCode/commit/1c5092214) | HH25 | Tobias Weber | TOFRes_monitor.comp: removed duplicate index variable |
| 2025-04-10 | [`dcb88ef59`](https://github.com/mccode-dev/McCode/commit/dcb88ef59) | HH25 | Tobias Weber | Res_monitor.comp: removed duplicate index variable |
| 2025-04-10 | [`a1e031444`](https://github.com/mccode-dev/McCode/commit/a1e031444) | HH25 | Tobias Weber | TOFRes_monitor.comp: updated for new cov-lib |
| 2025-04-10 | [`828914076`](https://github.com/mccode-dev/McCode/commit/828914076) | HH25 | Tobias Weber | Update Res_monitor.comp |
| 2025-04-10 | [`eac3ff946`](https://github.com/mccode-dev/McCode/commit/eac3ff946) | HH25-sao | Peter Willendrup | Suppress SPLIT in all cases |
| 2025-04-10 | [`774ea2bed`](https://github.com/mccode-dev/McCode/commit/774ea2bed) | HH25-sao | Peter Willendrup | Ensure NOSPLIT in OPENACC on SOA |
| 2025-04-10 | [`370b9a0cb`](https://github.com/mccode-dev/McCode/commit/370b9a0cb) | HH25-sao | Peter Willendrup | Suppress this rand01 call to let e.g. PowderN run |
| 2025-04-10 | [`bfbe67530`](https://github.com/mccode-dev/McCode/commit/bfbe67530) | HH25-sao | Peter Willendrup | Ensure NOSPLIT in OPENACC on SOA |
| 2025-04-10 | [`1e7013afc`](https://github.com/mccode-dev/McCode/commit/1e7013afc) | HH25-sao | Peter Willendrup | Suppress this rand01 call to let e.g. PowderN run |
| 2025-04-10 | [`5d265a086`](https://github.com/mccode-dev/McCode/commit/5d265a086) | HH25-sao | mads-bertelsen | Removed present clause for main loop |
| 2025-04-10 | [`0a74a15c2`](https://github.com/mccode-dev/McCode/commit/0a74a15c2) | HH25-sao | mads-bertelsen | Fixed logic allocation in particle struct |
| 2025-04-10 | [`4e59440f2`](https://github.com/mccode-dev/McCode/commit/4e59440f2) | hk25-multiparticle_trace | Peter Willendrup | Fixes for McXtrace Monitor_nD |
| 2025-04-10 | [`f43ae8e86`](https://github.com/mccode-dev/McCode/commit/f43ae8e86) | hk25-multiparticle_trace | Peter Willendrup | TODO SOA disable uservars for CI |
| 2025-04-10 | [`3275e8c7d`](https://github.com/mccode-dev/McCode/commit/3275e8c7d) | hk25-multiparticle_trace | Peter Willendrup | Fix MCPL_input_once |
| 2025-04-10 | [`cdea655a0`](https://github.com/mccode-dev/McCode/commit/cdea655a0) | hk25-multiparticle_trace | Peter Willendrup | Reenable CI tests for MCPL and NCrystal |
| 2025-04-10 | [`4d99a844f`](https://github.com/mccode-dev/McCode/commit/4d99a844f) | hk25-multiparticle_trace | Peter Willendrup | Temporary fixes for MCPL_output instr McXtrace |
| 2025-04-10 | [`afe9e7860`](https://github.com/mccode-dev/McCode/commit/afe9e7860) | hk25-multiparticle_trace | Peter Willendrup | Fixes for McXtrace MCPL_output |
| 2025-04-10 | [`393bcfab3`](https://github.com/mccode-dev/McCode/commit/393bcfab3) | hk25-multiparticle_trace | Peter Willendrup | Fix McXtrace MCPL_input |
| 2025-04-10 | [`588d3ea1a`](https://github.com/mccode-dev/McCode/commit/588d3ea1a) | hk25-multiparticle_trace | Peter Willendrup | Fixes for MCPL_input/MCPL_output |
| 2025-04-10 | [`b0093d749`](https://github.com/mccode-dev/McCode/commit/b0093d749) | hk25-multiparticle_trace | mads-bertelsen | Adjusted default number of components in a kernel to 3 |
| 2025-04-10 | [`2b0644ebc`](https://github.com/mccode-dev/McCode/commit/2b0644ebc) | hk25-multiparticle_trace | Peter Willendrup | Temporarily disable MCPL and NCrystal |
| 2025-04-10 | [`3b8760a86`](https://github.com/mccode-dev/McCode/commit/3b8760a86) | hk25-multiparticle_trace | Peter Willendrup | Render Monitor_nD functional (Test in INIT needs work for _particles) |
| 2025-04-10 | [`9a82c3ee5`](https://github.com/mccode-dev/McCode/commit/9a82c3ee5) | hk25-multiparticle_trace | Peter Willendrup | Allow use of Guide_gravity |
| 2025-04-10 | [`b6d0a31db`](https://github.com/mccode-dev/McCode/commit/b6d0a31db) | hk25-multiparticle_trace | mads-bertelsen | Now every 10 components get a compute kernel instead of every single one. |
| 2025-04-10 | [`1caa9069a`](https://github.com/mccode-dev/McCode/commit/1caa9069a) | hk25-multiparticle_trace | mads-bertelsen | Removed acc routine from raytrace function |
| 2025-04-10 | [`eefc93c7c`](https://github.com/mccode-dev/McCode/commit/eefc93c7c) | hk25-multiparticle_trace | mads-bertelsen | This branch has one loop per component instead of loop around all components |
| 2025-04-11 | [`2063f10d7`](https://github.com/mccode-dev/McCode/commit/2063f10d7) | HH25-simple-speedup | mads-bertelsen | Change to running particles in batches. |
| 2025-04-11 | [`5429f2dd0`](https://github.com/mccode-dev/McCode/commit/5429f2dd0) | hk25-multiparticle_trace | Peter Willendrup | Move into JSCtest category / allows --instr= run from mctest |
| 2025-04-11 | [`e4edcde7d`](https://github.com/mccode-dev/McCode/commit/e4edcde7d) | hk25-multiparticle_trace | Peter Willendrup | Suppress the inter-launch .. that mctest seems to choke on... |
| 2025-04-11 | [`8b83d26b8`](https://github.com/mccode-dev/McCode/commit/8b83d26b8) | hk25-multiparticle_trace | Peter Willendrup | Suppress unsupported features in this instr |
| 2025-04-11 | [`10e2e40e2`](https://github.com/mccode-dev/McCode/commit/10e2e40e2) | hk25-multiparticle_trace | Peter Willendrup | Rectify define structure |
| 2025-04-11 | [`60d1ce4d8`](https://github.com/mccode-dev/McCode/commit/60d1ce4d8) | hk25-multiparticle_trace | Peter Willendrup | Add _class_particle_soa* _particles, int soa_index |
| 2025-04-11 | [`f8cda3916`](https://github.com/mccode-dev/McCode/commit/f8cda3916) | hk25-multiparticle_trace | Peter Willendrup | Suppress OFF in Single_crystal in hope of running SX on SOA |
| 2025-04-11 | [`3e3e42743`](https://github.com/mccode-dev/McCode/commit/3e3e42743) | hk25-replicas | Jose Robledo | replace sort_absorb_last for replicate function in funnel mode |
| 2025-04-11 | [`650870fdc`](https://github.com/mccode-dev/McCode/commit/650870fdc) | hk25-replicas | Jose Robledo | add replicate function |
| 2025-04-13 | [`7675f0d56`](https://github.com/mccode-dev/McCode/commit/7675f0d56) | HH25-simple-speedup | Peter Willendrup | Temporarily suppres test loop output |
| 2025-04-13 | [`37739bbd5`](https://github.com/mccode-dev/McCode/commit/37739bbd5) | HH25-simple-speedup | Peter Willendrup | Remove routine pragma on raytrace() - otherwise code does not compile for openacc |
| 2025-04-16 | [`24193950f`](https://github.com/mccode-dev/McCode/commit/24193950f) | HH25-replicas | Peter Willendrup | Nah, work on every idx. (nota bene: indications of numerical discrepancy in BNL_H8) |
| 2025-04-16 | [`48f31fc89`](https://github.com/mccode-dev/McCode/commit/48f31fc89) | HH25-replicas | Peter Willendrup | Only work on every 2nd, the other gets updated if absorbed |
| 2025-04-16 | [`fc3bf64af`](https://github.com/mccode-dev/McCode/commit/fc3bf64af) | HH25-replicas | Peter Willendrup | Add return value in this fct |
| 2025-04-16 | [`d14bf2960`](https://github.com/mccode-dev/McCode/commit/d14bf2960) | HH25-replicas | Peter Willendrup | Remove old comp->name |
| 2025-04-16 | [`655450130`](https://github.com/mccode-dev/McCode/commit/655450130) | HH25-replicas | Peter Willendrup | Cherry-pick/integrate Joséreplica work from https://github.com/mccode-dev/McCode/tree/hack |
| 2025-04-16 | [`dbf461ef9`](https://github.com/mccode-dev/McCode/commit/dbf461ef9) | hk25-multiparticle_trace | Peter Willendrup | Put back to original location |
| 2025-04-17 | [`a29bad51a`](https://github.com/mccode-dev/McCode/commit/a29bad51a) | HH25 | Peter Willendrup | Allow use of "gpu_innerloop" also on cpu + suppress nvtx stuff |
| 2025-04-17 | [`3d26f5ef3`](https://github.com/mccode-dev/McCode/commit/3d26f5ef3) | HH25-replicas | Peter Willendrup | Reinstate missing } |
| 2025-04-17 | [`9a3d21768`](https://github.com/mccode-dev/McCode/commit/9a3d21768) | HH25-replicas | Peter Willendrup | Allow use of "gpu_innerloop" also on cpu + suppress nvtx stuff |
| 2025-04-17 | [`b5fe97b96`](https://github.com/mccode-dev/McCode/commit/b5fe97b96) | HH25-replicas | Peter Willendrup | Try reverting to simple copy + randstate restore |
| 2025-04-17 | [`7093d4264`](https://github.com/mccode-dev/McCode/commit/7093d4264) | HH25-replicas | Peter Willendrup | Ensure fp division |
| 2025-04-17 | [`6ea392fde`](https://github.com/mccode-dev/McCode/commit/6ea392fde) | HH25-replicas | Peter Willendrup | Simplified swap + can now be both ways, take only every other index. (still numerical disc |
| 2025-04-18 | [`cae60f15a`](https://github.com/mccode-dev/McCode/commit/cae60f15a) | HH25-post-count-comp-rands | Peter Willendrup | Add prototype counting number of random calls pr. comp. Output for PSI_DMC: |
| 2025-04-21 | [`1a828829b`](https://github.com/mccode-dev/McCode/commit/1a828829b) | HH25-post-count-comp-rands | Peter Willendrup | Add counter for "number of random calls" also McXtrace side |

</details>
