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

| | |
|---|---|
| Prototype branches | 8, with 118 unique non-merge commits |
| Best case | PSI_DMC 3.61× on GH200 |
| Worst case | Test_SX cases 1–3, 0.32× |
| On `main` today | none of it |

Contents: [Timeline](#timeline) · [Branches](#what-each-branch-holds) · [The results build](#the-results-build) ·
[What worked](#what-worked-and-what-didnt) · [Recipe](#recipe-a-third-trace-loop--dmultikerneln) ·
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

How the branches connect: `Helmholtz-hackathon-2025` → `…-limit-device2host-transfers` (back in via
mccode-dev/McCode#1932) and `…-sao` (#1934 in, #1936 out) → `hackathon25-multiparticle_trace` →
`hackathon25-replicas`. Branched straight off the integration branch: `…-simple-speedup`, `…-replicas`,
`…-post-count-comp-rands`.

## What each branch holds

| Branch | When, who | What it tried | Outcome |
|---|---|---|---|
| `Helmholtz-hackathon-2025` | synced from main 18 Mar; work 1–17 Apr · Peter, Tobias | Integration branch. MULTIKERNEL prototype (one kernel per component), nvtx ranges, `--multikernel` in mcrun (#1918, #1922). Tobias: Res_monitor/cov-lib race fixes and event output (#1929, #1933, #1937). Last commit makes `gpu_innerloop` usable on CPU. | Prototype. MULTIKERNEL was used for profiling only, with no timings recorded. |
| `…-limit-device2host-transfers` | 4–9 Apr · Peter | `NO_TRANSFORM_CHECKS` define; `acc update host` only for components named `*onitor`; skip copy-back of the instrument struct; MCPL_output fix. | No measurable difference (day 4: ILL_H5 1m58.8s vs 1m59.0s). Merged into the integration branch (#1932). |
| `…-sao` | 9–10 Apr · Mads, Emmanuel | Array-of-structs → struct-of-arrays in the code generator and runtime (`_class_particle_soa`, `soa_index`); RNG functions rewritten; mcMagnet removed; SPLIT suppressed. | Built and ran; on its own slightly slower (day 4). Merged into multiparticle_trace (#1936). |
| `hackathon25-multiparticle_trace` | 10–16 Apr · Mads, Peter | One parallel loop per component over the batch, then every 10, then every 3 components; per-ray while loop, JUMP and GROUP disabled. Peter made Monitor_nD, Guide_gravity, MCPL and Single_crystal (OFF removed) run on SoA, and set up the `JSCtest` example category. | **The results build** (`5429f2dd0`). |
| `hackathon25-replicas` | 11 Apr · José | `replicate()` to replace `sort_absorb_last` in FUNNEL: fill an absorbed neighbour with a copy at half weight, keeping its own randstate. | Does not compile as committed (`particles[i + 1] = particles[]`). Superseded by the next row. |
| `…-simple-speedup` | 11–13 Apr · Mads, Peter | Off `main`, not the SoA branch. Uses the array-of-structs layout, with one particle buffer per batch and `raytrace()` wrapping one parallel loop over the batch, so JUMP and SPLIT still work. The commit message notes it could be cut into kernels wherever no JUMP or SPLIT crosses. | No numbers. This is the start of the post-hackathon "sketch algorithm" in the conclusions note, and the stepping stone to the recipe below. |
| `…-replicas` | 16–17 Apr · Peter | José's replica idea ported to the array-of-structs layout on the integration branch, in several variants (every other index, both ways, plain copy with randstate restore). | Numerical discrepancy on BNL_H8; dropped. |
| `…-post-count-comp-rands` | 18–21 Apr · Peter | Counts random-number calls per component (McStas and McXtrace). | Diagnostic only. In PSI_DMC only the source draws random numbers. |

## The results build

### How we know which build gave the numbers

- At 11:11 on 11 Apr, [`5429f2dd0`](https://github.com/mccode-dev/McCode/commit/5429f2dd0) moved exactly the six
  instruments in the table into a new `JSCtest` example category, so `mctest --instr=` could run them:
  ILL_H22, PSI_DMC, Test_SX, Tomography, mini and templateNMX.
- Test_SX at that commit has six `%Example` lines, which gives the table rows Test_SX, Test_SX_2 … _6.
- [`speedups.pdf`](../presentations/day5/speedups.pdf) was added at 08:30 on 12 Apr. The branch has no commits in
  between, and the code at its tip is the same as at `5429f2dd0`. The last commit, `dbf461ef9`, only moves the
  folders back.
- The final slide shows a BNL_H8 profile with many small kernels, which only this branch produces.
  `simple-speedup` uses a single kernel, and `hackathon25-replicas` branched before `5429f2dd0`.

### Switched off in that build (`mcstas/src/cogen.c.in`)

- `keep_while = 0`: no `while(!ABSORBED)` loop, so each ray made a single pass and no JUMP back was possible
- `enable_jump = 0`, `enable_group = 0`
- `NOSPLIT` forced (`eac3ff946`), so the Test_SX `SPLITS=5/10` cases ran without SPLIT
- uservars not initialised, MAGNET removed, OFF geometry removed from Single_crystal (`f8cda3916`)
- kernel break every 3 components, hardcoded (`kernel_number = 3`, `b0093d749`)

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

## What worked and what didn't

| Idea | Where | Evidence | Verdict |
|---|---|---|---|
| Profile the monolithic kernel (nsys, ncu) | days 2–3 | 255 registers/thread, 12.5% theoretical occupancy (Test_SX); PSI_source 122 registers, 25% | **Worked**: the right diagnosis |
| One kernel per component (MULTIKERNEL) | integration branch, 1 Apr | Made profiling inside the instrument possible; no timings | Useful tool |
| Trim device↔host copies | limit-d2h | ILL_H5 1m58.8s vs 1m59.0s | No effect |
| Struct-of-arrays, still one kernel | sao | Day 4: slightly slower, though at a different launch size; "falsified" in the conclusions note | No effect |
| Batches of 1e6, kernel every 3 components, SoA | multiparticle_trace | 2.3× ILL_H22, 3.6× PSI_DMC, 1.6× Test_SX `order=1`; 0.3× Test_SX `order=0`, 0.7× Tomography | **Worked**, with features off |
| Rewrite the FUNNEL sort (readability, thrust) | José, Greg | "No measurable diff. yet" (day 4) | No effect |
| Replicas in place of `sort_absorb_last` | both replicas branches | Discrepancy on BNL_H8 | Failed |
| Fix races in Res_monitor / cov-lib | Tobias | Deterministic resolution output, good speed | **Worked** (correctness) |
| Ask a chatbot for missing pragmas | Emmanuel | "Not so easy" | Failed |
| Count random calls per component | post-count | PSI_DMC: only the source draws random numbers | Diagnostic |

The diagnosis was solid: the monolithic `raytrace()` kernel is limited by register pressure. What the result does not
settle is how the gain divides between two factors:
1. smaller launches, i.e. batches of 1e6;
2. smaller kernels.

The recipe measures both before building anything.

## Recipe: a third TRACE loop, `-DMULTIKERNEL=N`

Today `cogen_raytrace()` writes `raytrace()` and `raytrace_all()` for the default mode. `cogen_rt_funnel()` writes
`raytrace_all_funnel()` for `-DFUNNEL`. `mccode_main.c` picks one with `#ifndef FUNNEL`.

The third mode reuses the default mode's per-component blocks exactly as they are generated. It moves two per-ray
loops out to the host:
- the `while(!ABSORBED)` pass loop;
- each SPLIT loop.

It then puts a kernel boundary after every N components, including inside SPLIT regions. Every block is already
guarded by `if (!ABSORBED && _index == k)`, so each ray goes through the same statements in the same order with the
same RNG stream as in `raytrace()`. JUMP, GROUP and WHEN keep their meaning without new logic. SPLIT keeps its
branch-by-branch semantics, with a per-ray counter in a buffer replacing the loop variable. **Nothing is disabled.**

| Define | Loop | JUMP · GROUP · SPLIT |
|---|---|---|
| none | one kernel; one ray per thread runs the whole instrument | all, as specified |
| `-DFUNNEL` | batch of rays in a buffer; kernels split at SPLIT and at CPU/GPU changes; SPLIT compacts and duplicates | JUMP ignored; GROUP differs; SPLIT changes statistics |
| `-DMULTIKERNEL=N` | batch of rays in a buffer; pass loop and SPLIT loops on the host; a kernel every N components and at each SPLIT | all, with the same per-ray result as default (to be verified) |

### Rules

- **SPLIT** becomes a host `do { … } while (pending)` loop around the kernels of its region, nested exactly as
  today's generated `for` loops. Per SPLIT, one buffer holds each ray's saved entry state (`Split_S_particle`),
  counter, count (`SplitS_S`) and an active flag. Three small kernels carry today's loop code unchanged:
  - *enter*: `act = !ABSORBED`; save the ray; counter = 0; n = the SPLIT expression;
  - *begin*: today's loop-head body (back up randstate, restore the ray, restore randstate, `p /= n`);
  - *next*: `if (++counter >= n) act = 0`, plus a reduction of the active rays for the host.

  A ray that has finished its branches waits with `act = 0` while the others continue. Each ray still sees its own
  branches, and any nested SPLITs, in today's order. A JUMP back across a SPLIT behaves as it does today, because the
  pass loop around everything resolves it.
- **Kernel guard.** Each kernel lies at one SPLIT nesting depth. Its prologue is
  `if (done[pidx] || !act_S[pidx]) continue;`, using the innermost enclosing SPLIT S. A ray absorbed before a SPLIT
  therefore skips that region, just as the `if (!ABSORBED)` around today's SPLIT loop makes it do.
- **`_particle_save`** has to survive across kernels, so it moves to a buffer. With
  `#define _particle_save (psave[pidx])` the existing block text compiles unchanged.
- **NOACC/CPU components** also force a kernel boundary, using the same test as FUNNEL.
- **`--trace`** (mcdisplay) falls back to `raytrace_all()`, because rays from different kernels would interleave and
  break the trace parser.
- **Cost:**
  - memory: one extra particle buffer per SPLIT, plus `psave`, all of size `gpu_innerloop`;
  - launches: per pass, a SPLIT region's kernels run n times, plus 3 small kernels per branch;
  - in return, there is no FUNNEL-style compaction, which changes the statistics;
  - for JUMP-heavy instruments every pass launches every kernel, so the default mode stays the right choice there.

### Shape of the generated code

```c
#ifdef MULTIKERNEL
void raytrace_all_multikernel(unsigned long long ncount, unsigned long seed) {
  /* loops / gpu_innerloop set-up as in raytrace_all_funnel */
  _class_particle *particles = malloc(gpu_innerloop*sizeof(_class_particle));
  _class_particle *psave     = malloc(gpu_innerloop*sizeof(_class_particle));
  char *done = malloc(gpu_innerloop);
  #define _particle_save (psave[pidx])
  for (unsigned long long cloop=0; cloop<loops; cloop++) {
    #pragma acc parallel loop present(particles, psave, done)
    for (pidx...) {           /* init: same lines as raytrace_all */
      particles[pidx] = mcgenstate(); _uid; srandom(...);
      /* JUMP counters = 0, flag_nocoordschange = 0 */
      psave[pidx] = particles[pidx]; done[pidx] = 0;
    }
    long alive = gpu_innerloop;
    while (alive) {           /* = while(!ABSORBED), hoisted */
      #pragma acc parallel loop present(...)
      for (pidx...) { _class_particle *_particle = &particles[pidx];
        if (done[pidx]) continue;
        /* blocks for comps 1..k, same text as raytrace() */
#if (3 % MULTIKERNEL) == 0     /* emitted after each comp */
      }
      #pragma acc parallel loop present(...)
      for (pidx...) { _class_particle *_particle = &particles[pidx];
        if (done[pidx]) continue;
#endif
        /* ... blocks up to the SPLIT component S ... */
      }
#ifndef NOSPLIT                /* SPLIT at S, host side */
      #pragma acc parallel loop          /* enter */
      for (pidx...) if (!done[pidx]) {
        act_S[pidx] = !particles[pidx]._absorbed;
        if (act_S[pidx]) { Split_S[pidx] = particles[pidx];
          cnt_S[pidx] = 0; n_S[pidx] = (SPLIT expr); }
      }
      long pend_S;
      do {
        #pragma acc parallel loop        /* begin: today's loop head */
        for (pidx...) if (!done[pidx] && act_S[pidx]) {
          /* randbackup; restore Split_S; restore randstate; p /= n */
        }
#endif
        #pragma acc parallel loop present(...)
        for (pidx...) { _class_particle *_particle = &particles[pidx];
          if (done[pidx] || !act_S[pidx]) continue;
          /* blocks S..N, kernel breaks every N comps,
             nested SPLITs repeat this pattern */
        }
#ifndef NOSPLIT
        pend_S = 0;
        #pragma acc parallel loop reduction(+:pend_S)   /* next */
        for (pidx...) if (!done[pidx] && act_S[pidx]) {
          if (++cnt_S[pidx] >= n_S[pidx]) act_S[pidx] = 0;
          pend_S += act_S[pidx];
        }
      } while (pend_S);
#endif
      #pragma acc parallel loop          /* end of pass */
      for (pidx...) if (!done[pidx] && particles[pidx]._index > NCOMP)
        particles[pidx]._absorbed++;
      alive = 0;
      #pragma acc parallel loop reduction(+:alive)
      for (pidx...) {
        if (!done[pidx] && particles[pidx]._absorbed) {
          particle_restore(&particles[pidx], &psave[pidx]);
          done[pidx] = 1;
        }
        alive += !done[pidx];
      }
    }
  }
  free(particles); free(psave); free(done);
}
#endif
```

The kernel boundary is a preprocessor test on the component index, so N is chosen when the C code is compiled:
- `-DMULTIKERNEL` (=1, a kernel per component);
- `-DMULTIKERNEL=3`, and so on.

The code generator needs no new option.

### Steps

1. **Measure first (a day, mostly runs).** Use the six JSCtest instruments plus BNL_H8 on GH200, keeping `-n` and
   `--seed` fixed throughout.
   - a. Default mode at `--gpu_innerloop=2e9` and at `1e6`. This needs no code change and tests the launch-size
     explanation.
   - b. `-DFUNNEL`, and FUNNEL with a kernel break whenever `comp->index % N == 0` (about 3 lines in
     `cogen_rt_funnel()`; throw the hack away afterwards).

   If (a) gives most of the 2×, the fix is a sensible default for `--gpu_innerloop` and MULTIKERNEL is not needed. If
   only SoA reproduces the gain, the plan changes. Build MULTIKERNEL only if (b) clearly beats (a).
2. **Extract, don't copy.** Move the per-component block emission out of `cogen_raytrace()` into one static helper.
   Split the SPLIT open/close emission into two parts:
   - the loop-head body, which is shared;
   - its wrapper: today's `for`, or the host `do/while` with its enter and next kernels.

   Do the same for the ray-init lines that `raytrace_all()` and `raytrace_all_funnel()` already duplicate.
3. **Write `cogen_rt_multikernel()`** next to `cogen_rt_funnel()`, as sketched above, and call it from the same place
   in `cogen.c.in`. Raise the same "cannot allocate, use a smaller --gpu_innerloop" error as FUNNEL, with
   `exit(-1)`.
4. **Runtime.**
   - `mccode-r.h.in`: `#if defined(FUNNEL) && defined(MULTIKERNEL)` → `#error`.
   - `mccode_main.c`: under `MULTIKERNEL`, call `raytrace_all()` when `mcdotrace` is set and
     `raytrace_all_multikernel()` otherwise.
   - Unlike FUNNEL, keep it enabled on CPU, because the CPU build is the correctness check.
5. **mcrun/mxrun.** Add `--multikernel[=N]` → `-DMULTIKERNEL=N` next to `--funnel` in `mcrun.py`/`mccode.py`. The
   hackathon's `4cb836307` already had the flag. Update `tools/Python/mcrun.md`.
6. **Record it.** Add an ADR in `docs/GRAMMAR/ADR-records/` (no grammar change). Flag that mccode-antlr's
   `c_raytrace.py` needs the same port.
7. **Verify.**
   - **CPU:** fixed `--seed`, fixed `-n`, and `--gpu_innerloop` smaller than `-n`. Compare default with
     `MULTIKERNEL=1` and `=3`.
   - **Instruments:** JUMP (including ITERATE), GROUP, single and nested SPLIT, and a SPLIT inside a JUMP loop, in
     both McStas and McXtrace.
   - **Per-ray identity:** `MCPL_output` event lists, sorted by `_uid`, must match.
   - **Monitors:** should agree to rounding, since rays reach the bins in a different order.
   - **GPU (nvc):** compare against default within error bars, then time and profile with nsys/ncu, checking
     registers and occupancy per kernel.

   The sorted event comparison is the one check that fails if the hoisting is wrong.

### Left out on purpose

- **SoA particle layout.** It touches every component that takes `_particle`, plus the RNG macros and uservars. It
  was slower on its own and was called falsified in April 2025. Add it only if step 1 shows the array-of-structs
  layout cannot get the gain.
- **Replicas instead of `sort_absorb_last`.** Numerical discrepancy; not adopted.
- **Device→host transfer trimming and `NO_TRANSFORM_CHECKS`.** No measurable difference.

## Open questions

- Which build REF was. Re-measuring in step 1 makes this moot.
- Why Test_SX got slower with `order=0` (cases 1–3) and faster with `order=1`. One guess is that the hkl search in
  Single_crystal dominates one kernel, so splitting buys nothing while the batch buffer costs memory traffic. The
  conclusions note already singles out `hkl_search` for the post-hackathon algorithm.
- A default batch size for buffer modes. `gpu_innerloop` defaults to INT_MAX, which is far too large to allocate for
  FUNNEL or MULTIKERNEL; the hackathon used 1e6.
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
