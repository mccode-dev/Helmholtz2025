# Recipe: porting the hackathon trace algorithm to today's McCode as `-DMULTIKERNEL=N`

This is a step-by-step guide for adding a third TRACE loop to the McCode code generator, next to today's default loop
and `-DFUNNEL`. See [README.md](README.md) for the hackathon background, the evidence, and why this design.

Line numbers are for `main` at [`8fdd1c191`](https://github.com/mccode-dev/McCode/commit/8fdd1c191) (15 Dec 2026). Check them before editing, because `main` moves.

**Goal.** Trace a batch of rays through the instrument as a sequence of smaller GPU kernels. This is the idea behind
the hackathon speedup. Unlike the hackathon build, which disabled them, this version keeps every feature: JUMP
(including ITERATE), GROUP, WHEN, SPLIT (including nested), EXTEND, uservars, NOACC/CPU components and `--trace`.
Each ray must take exactly the same path as in the default loop, giving per-ray identical results.

## 0. Before writing any code: measure

The hackathon result mixes three changes: batches of 1e6 rays, a kernel every 3 components, and the struct-of-arrays
layout. Separate them first, on GH200, with the six `JSCtest` instruments (from [`hackathon25-multiparticle_trace`](https://github.com/mccode-dev/McCode/tree/hackathon25-multiparticle_trace)) (ILL_H22, PSI_DMC, Test_SX, Tomography, mini,
templateNMX) plus BNL_H8. Keep `-n` and `--seed` the same in every run.

| Run | Code change | Tests |
|---|---|---|
| a. default, `--gpu_innerloop=2e9` | none | baseline |
| b. default, `--gpu_innerloop=1e6` | none | launch size alone |
| c. `-DFUNNEL`, `--gpu_innerloop=1e6` | none | batching with today's kernels |
| d. FUNNEL + a kernel break every N components | about 3 lines, thrown away after | kernel size alone |

For (d): in `cogen_rt_funnel()` (`mccode/src/cogen.c.in:2187`), the kernel-break test is
`if (!first && ((comp->cpuonly != cpuonly_last) || comp->split))`, and the same expression opens a new loop just below
it. Add `|| comp->index % N == 0` to both. FUNNEL ignores JUMP, so leave out instruments that use JUMP.

A ready-to-run script for these runs is in [step0/](step0/README.md). Its `kbreak.patch` makes (d) a define,
`-DFUNNEL_KBREAK=N`.

**What to do next, depending on the results:**
- **(b) ≈ 2× over (a):** stop here. The fix is a sensible default for `gpu_innerloop` (today it is INT_MAX, set at
  `common/lib/share/mccode-r.c:89`).
- **(d) clearly beats (b) and (c):** build MULTIKERNEL as below.
- **Neither:** the struct-of-arrays layout was the real ingredient. Rethink the plan before building anything.

**Outcome (GH200, December 2026; [step0/](step0/README.md#result-gh200-december-2026)):**
- (b) is no general fix: 2× on ILL_H22, but 20–60 % slower elsewhere.
- (d) beats (b) and (c) on ILL_H22: 5.3× over (a) with one kernel per component, against 3.3× for FUNNEL. So
  **build MULTIKERNEL, with N = 1 as the default.** Larger N isn't safe: N = 10 is slower than no breaks.
- Judge with FOM = (I/ERR)² / t, not time, wherever the statistics may differ. FUNNEL's SPLIT made PSI_DMC 3.6×
  faster but 10× worse in FOM.
- SPLIT must be exact and fully parallel. FUNNEL's `sort_absorb_last` is the likely reason Test_SX is 3.5× slower
  under FUNNEL even at `SPLITS=1`.

**Round 2 (exact SPLIT and atomic compaction in FUNNEL, [step0/](step0/README.md#result-gh200-december-2026)):**
- **Atomic compaction confirmed as the main FUNNEL cost on SPLIT instruments.**
- **Exact `SPLIT N` with atomic compaction is fair and fast:** 6.8× on BNL_H8 and 2.7× on PSI_DMC, with mode a's
  statistics. Exact SPLIT alone, with the old compaction, is slower than mode a on BNL_H8.
- **One kernel per component** helps ILL_H22 (no SPLIT), but costs 12–19 % on SPLIT instruments. N = 1 is still the
  right value where kernel breaks are used, but they shouldn't be the default for every instrument.
- **A thread-local ray copy** in each FUNNEL kernel, as the default loop holds the ray, takes exact SPLIT with atomic
  compaction to 8.9× on BNL_H8 and 3.05× on PSI_DMC (step 0 mode h). Without kernel breaks it is nowhere slower;
  with one kernel per component it is slower everywhere (mode h1), ILL_H22 2.7× instead of 5.3×.
- **A register cap of 128** (`-gpu=maxregcount:128`) helps both loops on most instruments, so speedups should be
  measured against a capped default loop: 7.7× BNL_H8, 4.7× ILL_H22, 2.9× PSI_DMC.
- **This changes the plan's premise.** Every fair gain so far comes from FUNNEL plus small changes, none of which
  needs JUMP. The McCode branch [`funnel-atomic-compaction`](https://github.com/mccode-dev/McCode/tree/funnel-atomic-compaction) has
  them all. Improving FUNNEL may make the MULTIKERNEL loop below unnecessary, unless JUMP support or per-ray identity
  with the default loop are required. Not decided.

## 1. Why the design keeps every feature

The function `raytrace()` written by `cogen_raytrace()` (`cogen.c.in:1864`; its shape is documented in the comment
above it) has this structure:

```
_particle_save = *_particle;  JUMP counters = 0;  flag_nocoordschange = 0;
while (!ABSORBED) {                              // one "pass"
  [SPLIT at S: if (!ABSORBED) { save; for (branch) { loop head;]
  transform to comp k;                           // runs every pass, outside the guard
  if (!ABSORBED && _index == k) { trace comp k; JUMP / GROUP logic; _index++; }
  ... one such block per component ...
  [} } closing SPLIT loops]
  if (_index > NCOMP) ABSORBED++;
}
particle_restore(_particle, &_particle_save);
```

A ray carries all of its state in its `_class_particle`: position, `_index`, `_absorbed`, `_logic` (JUMP counters,
GROUP flags), `flag_nocoordschange`, `randstate` and uservars. Only these locals in `raytrace()` live across blocks:

- `_particle_save`;
- per SPLIT: `Split_<S>_particle`, `Split_<S>_counter`, `SplitS_<S>`, and `randbackup` (used inside the loop head only).

Each of the two loops is therefore ordinary control flow over a ray whose state is complete:
- **`while(!ABSORBED)`** can move to the host as a loop over passes, because every block is already guarded by `_index`.
- **Each SPLIT `for`** can move to the host as a `do/while` over branches, with its locals moved into per-ray buffers.

After that, a kernel boundary can go between any two blocks. Each ray still executes the same statements in the same
order on the same RNG stream. Rays that have finished, or are waiting, simply skip kernels.

**Check this assumption first.** Generate C for an instrument with JUMP, GROUP and nested SPLIT, and search
`raytrace()` for locals declared outside the component blocks. If anything beyond the list above shows up, it needs a
buffer too.

## 2. Generated code

### Buffers (all of length `gpu_innerloop`, `malloc`ed like FUNNEL's)

Under the default `-gpu=mem:managed`, these work with `present(...)`, as FUNNEL's buffers already do.

| Buffer | Replaces |
|---|---|
| `particles[]` | `particleN` in `raytrace_all()` |
| `psave[]` | `_particle_save`, via `#define _particle_save (psave[pidx])` so the existing block text compiles unchanged |
| `done[]` (char) | the `while (!ABSORBED)` exit |
| per SPLIT S: `Split_S_buf[]`, `cnt_S[]`, `n_S[]` (int), `act_S[]` (char) | `Split_S_particle`, `Split_S_counter`, `SplitS_S`, being inside the loop |

### Guards

For each SPLIT nesting depth, cogen keeps a guard expression:
- top level: `!done[pidx]`;
- inside S1: `!done[pidx] && act_S1[pidx]`;
- inside S2 within S1: `… && act_S2[pidx]`.

Every kernel starts with `if (!(GUARD)) continue;` for its depth. The *enter* kernel of a SPLIT uses the guard of the
enclosing depth.

### Layout

```c
#ifdef MULTIKERNEL
void raytrace_all_multikernel(unsigned long long ncount, unsigned long seed) {
  /* loops / gpu_innerloop / printf-undef set-up: as raytrace_all_funnel() */
  /* malloc particles, psave, done, per-SPLIT buffers; on failure: message + exit(-1) */
  #define _particle_save (psave[pidx])
  for (unsigned long long cloop = 0; cloop < loops; cloop++) {

    #pragma acc parallel loop present(...)          /* init */
    for (unsigned long long pidx = 0; pidx < gpu_innerloop; pidx++) {
      /* body of raytrace_all()'s inner loop up to raytrace(): mcgenstate, _uid, srandom */
      /* prologue of raytrace(): DEBUG_ENTER/STATE, JUMP counters = 0, flag_nocoordschange = 0 */
      psave[pidx] = particles[pidx]; done[pidx] = 0;
    }

    long alive = gpu_innerloop;
    while (alive) {                                  /* = while(!ABSORBED) */

      #pragma acc parallel loop present(...)
      for (pidx...) { _class_particle *_particle = &particles[pidx];
        if (!(GUARD_0)) continue;
        /* component blocks, same text as raytrace() */
#if (7 % MULTIKERNEL) == 0                          /* after component 7, likewise after each */
      }
      #pragma acc parallel loop present(...)
      for (pidx...) { _class_particle *_particle = &particles[pidx];
        if (!(GUARD_0)) continue;
#endif
        /* ... up to the block before SPLIT component S ... */
      }

#ifndef NOSPLIT
      #pragma acc parallel loop present(...)        /* SPLIT S: enter */
      for (pidx...) if (GUARD_0) {
        _class_particle *_particle = &particles[pidx];
        act_S[pidx] = !ABSORBED;                     /* today: if (!ABSORBED) { ... } */
        if (act_S[pidx]) { Split_S_buf[pidx] = *_particle; cnt_S[pidx] = 0; n_S[pidx] = (SPLIT expr); }
      }
      long pend_S;
      do {
        #pragma acc parallel loop present(...)      /* SPLIT S: begin = today's loop head */
        for (pidx...) if (GUARD_S) {
          _class_particle *_particle = &particles[pidx];
          /* randbackup = randstate;
             if (cnt_S > 0) { DEBUG_LEAVE(); particle_restore(_particle, &_particle_save); ... }
             *_particle = Split_S_buf[pidx]; randstate = randbackup;
             p /= n_S[pidx] > 0 ? n_S[pidx] : 1; */
        }
#endif
        /* kernels for the blocks from S onwards, prologue if (!(GUARD_S)) continue;
           breaks every MULTIKERNEL components; a nested SPLIT repeats this pattern */
#ifndef NOSPLIT
        pend_S = 0;
        #pragma acc parallel loop present(...) reduction(+:pend_S)   /* SPLIT S: next */
        for (pidx...) if (GUARD_S) {
          if (++cnt_S[pidx] >= n_S[pidx]) act_S[pidx] = 0;
          pend_S += act_S[pidx];
        }
      } while (pend_S);
#endif

      alive = 0;
      #pragma acc parallel loop present(...) reduction(+:alive)     /* end of pass */
      for (pidx...) if (!done[pidx]) {
        _class_particle *_particle = &particles[pidx];
        if (_particle->_index > NCOMP) ABSORBED++;  /* as today, after the SPLIT loops close */
        if (ABSORBED) { DEBUG_LEAVE(); particle_restore(_particle, &_particle_save); DEBUG_STATE(); done[pidx] = 1; }
        alive += !done[pidx];
      }
    }
  }
  #undef _particle_save
  /* free buffers; re-enable printf as raytrace_all() does */
}
#endif
```

The kernel boundary is a preprocessor test on the component index, written by cogen after every component:
`#if (k % MULTIKERNEL) == 0`. `-DMULTIKERNEL` (which defines it as 1) gives a kernel per component; `-DMULTIKERNEL=3`
gives one every 3 components. So N is chosen at C compile time, with no new code-generator option.

**Further kernel boundaries are always emitted (they are not optional):**
- at each SPLIT: around the enter, begin and next kernels;
- where `comp->cpuonly` changes. Use the same test as FUNNEL; CPU sections get FUNNEL's
  `#pragma acc parallel loop device_type(host)` under `MULTICORE`.

## 3. Steps

1. **Extract the shared emission in `cogen.c.in`, don't copy it.** DRY: the same text must feed both loops, or they
   will drift apart.
   - Move the body of the component loop in `cogen_raytrace()` (from `coutf("    /* begin component …` to
     `/* end component … */`) into `static void cogen_trace_block(struct comp_inst *comp)`. `raytrace()` and
     `cogen_rt_multikernel()` both call it.
   - Move the SPLIT loop-head body (randbackup, restore, `p /=`) into `static void cogen_split_head(struct comp_inst *comp)`.
     Today's `for` wrapper and the new *begin* kernel both call it.
   - The ray-init lines (`mcgenstate`, `_uid`, `srandom`) are already duplicated between `raytrace_all()` and
     `raytrace_all_funnel()`. Make them one helper while you are there.
   - Generate C for a few instruments before and after the extraction. The output must be unchanged, byte for byte,
     for the default and FUNNEL modes.
2. **Add `int cogen_rt_multikernel(struct instr_def *instr)`** after `cogen_rt_funnel()`, and call it next to it
   (`cogen.c.in:3297`). It walks `instr->complist` once:
   - keep a stack of open SPLITs, and from it the current `GUARD` string;
   - at a SPLIT: close the current kernel, emit *enter*, `do {` and *begin*, open a kernel, push;
   - after each block: emit the `#if (k % MULTIKERNEL) == 0` break, and also break on a `cpuonly` change;
   - at the end: close the kernel, then for each open SPLIT (innermost first) emit *next* and `} while (pend_S);`,
     then the end-of-pass kernel.
   - Print a line per kernel, as FUNNEL does (`-> GPU kernel from component …`).
3. **Runtime** (`common/lib/share/`):
   - `mccode-r.h.in`, after the FUNNEL/`CPUFUNNEL` block (about line 266):
     `#if defined(FUNNEL) && defined(MULTIKERNEL)` → `#error "Use only one of FUNNEL and MULTIKERNEL"`.
     Do not disable MULTIKERNEL on CPU: the CPU build is the correctness check.
   - `mccode_main.c:172`, the dispatch: under `MULTIKERNEL`, call `raytrace_all()` when `mcdotrace` is set (mcdisplay
     needs one ray at a time) and `raytrace_all_multikernel()` otherwise. Print a NOTE line as FUNNEL does.
4. **mcrun / mxrun** (shared code):
   - `tools/Python/mcrun/mcrun.py:281`: next to `--funnel`, add
     `add('--multikernel', nargs='?', const='1', metavar='N', help='batched trace, one GPU kernel per N components')`.
   - `tools/Python/mcrun/mccode.py:268`: add `cflags += ' -DMULTIKERNEL=%s ' % self.options.multikernel`.
   - Update `tools/Python/mcrun.md`. Don't hand-edit the `.html`.
   - The hackathon's commits [`4cb836307`](https://github.com/mccode-dev/McCode/commit/4cb836307) / [`3b5d1b04f`](https://github.com/mccode-dev/McCode/commit/3b5d1b04f) show the earlier version of this flag.
5. **Record it:**
   - add `docs/GRAMMAR/ADR-records/ADR_<yyyymmdd>_MULTIKERNEL_TRACE.md` from `template.md`. The grammar does not
     change, so the `INSTRUMENT_Grammar` docs need no edit;
   - open an issue for mccode-antlr: `translators/c_raytrace.py` needs the same loop;
   - add CHANGES entries for McStas and McXtrace (after go-ahead).
6. **Verify on CPU (correctness):**
   - **Instruments:** McStas `examples/Tests_grammar/`: `Unittest_JUMP_ITERATE`, `Unittest_JUMP_RELATIVE`,
     `Unittest_JUMP_WHEN`, `Unittest_SPLIT`, `Unittest_SPLIT_sample`, `Test_GROUP`, `Test_GROUP_restore`. Add the
     McXtrace `Tests_grammar` counterparts, plus PSI_DMC and Test_SX (`SPLITS=5/10`). Add one small test with a SPLIT
     inside a JUMP ITERATE loop, if none exists.
   - **Settings:** fixed `--seed`, fixed `-n`, and `--gpu_innerloop` smaller than `-n` so that batching happens.
     Compare default, `MULTIKERNEL=1` and `MULTIKERNEL=3`.
   - **Pass criteria:**
     - `MCPL_output` event lists, sorted by `_uid`, are identical between modes. This is the check that catches a
       wrong hoisting.
     - Monitors agree to rounding. Rays reach the bins in a different order, so bit-identity is not expected.
     - `mcdisplay --trace` output is unchanged (it uses the fallback).
7. **Verify on GPU (speed):**
   - `nvc -acc=gpu -gpu=mem:managed -fast -DOPENACC -DMULTIKERNEL=N` for N = 1, 3 and 10.
   - Compare monitors against the default mode within error bars.
   - Time against runs (a)–(d) from step 0.
   - Profile with nsys/ncu: registers and occupancy per kernel, and launch overhead per SPLIT branch.
   - Untested so far: MSVC, Linux gcc/clang and macOS. Report each one that you run.

## 4. Numerical behaviour

- **Intended:** per-ray identical to the default loop: same statements, same order, same RNG stream, same SPLIT branch
  weights.
- **Expected to differ:** the order in which rays reach shared accumulators. That gives monitor sums equal to rounding
  on CPU, and atomics on GPU, as today.
- This is a claim until step 6 passes. Call it out in the PR.

## 5. Costs and limits

- **Memory:** `(2 + number of SPLITs) × gpu_innerloop × sizeof(_class_particle)`. The default `gpu_innerloop` is
  INT_MAX, which can't be allocated; pick a sensible default for the buffer modes (the hackathon used 1e6). Both FUNNEL
  and MULTIKERNEL need this.
- **Launches per pass:** each kernel outside SPLIT regions runs once. The kernels inside a SPLIT region run once per
  branch, plus 3 small kernels (*enter*, *begin*, *next*) per branch. One more kernel runs at the end of the pass.
  - JUMP ITERATE loops add a pass per iteration, so JUMP-heavy instruments may be faster in the default mode.
  - If SPLIT launch overhead dominates, fold *begin* into the region's first kernel and *next* into its last.
- **Out of scope:** the struct-of-arrays layout, FUNNEL's compaction, and the replica/importance-splitting variants.
  See the README for the reasons.

## 6. DRAFT idea: double-buffered work queue

> **DRAFT, not decided.** An alternative to the host-side pass and SPLIT loops of sections 2–3, raised in
> December 2026 after step 0. It is recorded here for discussion and has no prototype yet.

**Idea.** Two device buffers of rays: an *active* buffer being traced, and a *next* buffer collecting work for the
following pass.
- An ABSORBED ray frees its slot in the active buffer.
- A SPLIT queues the parent's copies for the next buffer.
- A JUMP queues the ray for the next buffer.
- When a pass over the active buffer ends, the buffers swap.
- Tracing loops until `ncount` rays have been generated and both buffers are empty.

GPU path tracers know the pattern as "wavefront" or "work-queue" tracing.

**One pass:**
1. Fill the active buffer: carried-over work first, then fresh source rays into the remaining free slots. A fresh
   ray gets `_uid` from a generation counter, so its seed doesn't depend on scheduling.
2. Run one kernel per component k, each acting only on rays with `_index == k`, guarded as today. At a SPLIT, the
   parent continues with weight `p/N` and the other copies are queued. A JUMP is queued with `_index` set to its
   target.
3. Swap the buffers. Stop when the generation counter has reached `ncount` and both buffers are empty.

**Open points:**
- **Refill timing.** Fresh rays enter at component 1, so free slots can only be refilled at the start of a pass.
- **Copy explosion.** Nested SPLITs give N₁·N₂·… copies (580 per ray in PSI_DMC, 1000 in BNL_H8), which can overflow
  the next buffer within one pass. Queue one record per SPLIT instead: the particle state at the SPLIT plus a counter
  of copies still to make. The fill step turns records into copies as slots become free, carried work before fresh
  rays. Memory is then bounded by the number of open records.
- **RNG.** Today a SPLIT copy continues the random stream where the previous copy stopped (the `randbackup` save and
  restore in the default SPLIT loop of `cogen_raytrace()`). A parallel queue can't reproduce that order, so each copy
  needs its own seed at creation, e.g. a hash of `_uid`, the SPLIT component index and the copy number. A
  commented-out `srandom(_hash(...))` in the same loop sketches this. The result is reproducible for any buffer size,
  but not per-ray identical to the default loop: a numerical-behaviour change to flag and validate by FOM.
- **JUMP.** A JUMP back can also stay in its slot with `_index` set to the target, since the next pass sweeps every
  component again. JUMP ITERATE counters are per-ray locals today (`cogen.c.in:1900`) and would move into the
  particle struct. Dropping JUMP from the batched modes is an option: only one McStas example uses it
  (`Tests_grammar/Test_Jump_Iterate`; in McXtrace, SOLEIL), and the default loop stays as a fallback.
- **Divergence.** After refills, rays in one pass sit at many different components, so each kernel skips more threads
  than in step 0's d1. This is the main unknown.
- **Queue append.** Use an atomic on the tail index (`#pragma acc atomic capture`) instead of a sort. The
  `atomic.patch` experiment in [step0/](step0/README.md) tests this on today's FUNNEL compaction.

**First test.** A prototype behind a define:
- ILL_H22 against step 0's d1, to see whether refilling pays off without SPLIT;
- PSI_DMC, BNL_H8 and Test_SX, judged by FOM against mode a;
- `Test_Jump_Iterate`, for correctness, if JUMP stays in.
