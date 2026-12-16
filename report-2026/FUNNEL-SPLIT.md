# Exact `SPLIT N` in FUNNEL: investigation

*December 2026. Line numbers are for McCode `main` at `8fdd1c191`. A prototype of option B exists as
[`step0/split.patch`](step0/split.patch), `-DFUNNEL_EXACTSPLIT`; it has been checked on CPU and measured on GH200.*

## What FUNNEL does at a SPLIT today

`cogen_rt_funnel()` (`mccode/src/cogen.c.in:2300–2310`) ends the kernel before a SPLIT component and calls
`sort_absorb_last(particles, pbuffer, livebatchsize, gpu_innerloop, 1, &mult)` (`common/lib/share/mccode-r.c:5130`):

1. It compacts the L live rays to the front of the buffer, using 1024 device threads that each work through about
   C/1024 rays one at a time (C = `gpu_innerloop`).
2. It sets `mult = C / L`, rounded down. If `mult ≤ 1`, it returns without splitting.
3. Otherwise it divides every live ray's weight by `mult` and copies each ray `mult − 1` times into the free slots.
   Each copy takes the random state of the dead ray that was in its slot.

The instrument's `SPLIT N` expression is never used. The number of copies depends on how many rays survive to the
SPLIT in each batch:

| Instrument | SPLITs | Seen in step 0 (FUNNEL against mode a) |
|---|---|---|
| PSI_DMC | `SPLIT 10` at the monochromator, `SPLIT 58` at the sample | 37× fewer detector events, FOM 0.10× |
| BNL_H8 | three bare `SPLIT`s (10 each) | 1.5× more detector events, FOM 1.6× |
| Test_SX | `SPLIT SPLITS` at the sample | every ray reaches the sample, so `mult = 1`: no split for any `SPLITS` |

The PSI_DMC explanation is likely but not checked against `mult` itself. The buffer is already well filled after the
monochromator's split, so the sample's `SPLIT 58` gets a multiplier near 1.

The estimate stays unbiased, because weights are divided by the copies actually made. But the statistics are not
those of `SPLIT N`, so FUNNEL and the default loop can't be compared on time.

## Requirements

- Exactly N copies per ray at every SPLIT, each with weight `p/N`, as in the default loop.
- Independent random streams for the copies, reproducible whatever the buffer size.
- Device memory bounded and known before the run.
- JUMP may stay unsupported in FUNNEL. Only one McStas example instrument uses it
  (`Tests_grammar/Test_Jump_Iterate`), and the default loop remains the fallback, also on CPU.

## Options

| Option | Exact | Memory | Verdict |
|---|---|---|---|
| A. Expand only when `L·N ≤ C` | only when it fits | C | Not enough alone: no exact answer when it doesn't fit |
| B. Rounds per SPLIT: rerun the rest of the instrument for as many copies as fit, until all N are done | yes | (1 + number of SPLITs) · C | **Recommended** |
| C. Pick the batch size so that every SPLIT fits | yes | C | Needs C ≥ batch · N₁ · N₂ · … (580 in PSI_DMC, 1000 in BNL_H8): tiny batches |
| D. Double-buffered work queue ([RECIPE.md §6](RECIPE.md#6-draft-idea-double-buffered-work-queue)) | yes | 2 · C + records | More general (could carry JUMP), but a larger change |

### Option B in detail

FUNNEL has no JUMP and no pass loop, so a ray only moves forward. Each SPLIT therefore becomes a host loop over
*rounds*, opened where the SPLIT sits in today's single `raytrace_all_funnel()`. All of these loops close at the end
of the batch, so nested SPLITs simply nest:

```c
/* at SPLIT X, inside the batch loop */
long L = sort_absorb_last(particles, pbuffer, livebatchsize, C, 0, NULL);  /* compact only */
long N = <SPLIT expression>;                    /* host-side, once per batch */
copy particles[0:L] -> split_save_X[0:L];       /* rays arriving at X */
long per = L > 0 ? C / L : 1;                   /* copies that fit in one round */
for (long done = 0; L > 0 && done < N; done += per) {
  livebatchsize = funnel_split_expand(particles, split_save_X, L, min(per, N - done), done, N, C);
  /* kernels from X onwards, unchanged; a later SPLIT opens its own loop here */
  ...
} /* closed at the end of the batch, with any inner SPLIT loops */
```

An inner SPLIT's save buffer is refilled automatically in every round of the outer one. In the code generator this
amounts to emitting a loop header at each SPLIT and the matching closing braces at the end of the batch, instead of
restructuring into functions.

**Details:**
- **Weights:** each copy gets `p/N`, exactly as in the default loop.
- **RNG:** copy 0 keeps the ray's own random state. Copy j > 0 is reseeded from a hash of j and the ray's random state
  at the SPLIT. All copies of one source ray share a `_uid`, but their states already differ after an outer SPLIT, so
  hashing the state gives every lineage its own seed. The result doesn't depend on buffer size, rounds or ray order.
  It is still a numerical change compared with the default loop, where copy j continues copy j − 1's stream.
- **SPLIT expression:** the default loop evaluates `SPLIT <exp>` per ray, while the rounds need a single N per batch,
  evaluated on the host. Instrument parameters, as in Test_SX's `SPLITS`, work. An expression that reads ray state
  fails to compile in the prototype, because the host code has no `_particle`. A real implementation should detect
  this in the code generator and refuse with a clear message.
- **Rounds:** `ceil(L·N / C)` per SPLIT per batch. When few rays survive to the SPLIT, that is a single round. The cost
  per round is the kernel launches of the rest of the instrument, plus one expand and one compaction.
- **Memory:** one save buffer of C rays per SPLIT, as estimated for MULTIKERNEL in
  [RECIPE.md §5](RECIPE.md#5-costs-and-limits).
- **Unchanged:** CPU-only sections, monitors (they accumulate inside the kernels), GROUP, and the kernel breaks from
  `kbreak.patch`. Without `-DFUNNEL_EXACTSPLIT`, FUNNEL's code is as before.
- **Known limit: small kernels after heavy absorption.** If few rays reach a late SPLIT (say 100 rays × 58 copies at
  PSI_DMC's sample), the rest of that batch runs as kernels of a few thousand threads, leaving most of the GPU idle.
  Exact SPLIT fixes the statistics, not this. Fixing it means gathering rays across batches, which is what the DRAFT
  work queue in [RECIPE.md §6](RECIPE.md#6-draft-idea-double-buffered-work-queue) does.
- **Not handled:** a SPLIT on the very first component, which today's FUNNEL skips as well.

### The prototype: `split.patch`

- **`cogen_rt_funnel()`:** allocates `split_save_<comp>` per SPLIT, emits the compaction, save and round loop at each
  SPLIT, and closes the loops at the end of the batch. Everything is under `#ifdef FUNNEL_EXACTSPLIT`.
- **`mccode-r.c`:** a new `funnel_split_expand()`, one thread per copy, which sets the weights and reseeds. Its
  prototype is in `mccode-r.h.in`.
- **Compaction:** the existing `sort_absorb_last()` with `flag_split = 0`.

## Checked on CPU

macOS arm64, clang, `-DFUNNEL -DCPUFUNNEL`, buffer = ncount:

| Instrument | Default loop: N events | FUNNEL today | Exact SPLIT |
|---|---|---|---|
| PSI_DMC, 5e5 rays | 95 785 | 2 598 | 95 012 |
| BNL_H8, 5e5 rays | 13 254 | 19 888 | 12 991 |
| Test_SX `SPLITS=1 / 5 / 10`, 2e5 rays | 2.0e5 / 1.0e6 / 2.0e6 | 2.0e5 for all three | 2.0e5 / 1.0e6 / 2.0e6 |
| ILL_H22 (no SPLIT) | 37 787 | 37 787 | 37 787, identical values |

**Intensity, compared over many seeds** (mean ± standard error of the mean):

| Instrument | Seeds | Default loop | Exact SPLIT | Difference |
|---|---|---|---|---|
| BNL_H8, 1e6 rays | 64 | 9.585 ± 0.021 ×10⁻¹⁰ | 9.607 ± 0.021 ×10⁻¹⁰ | +0.75σ |
| PSI_DMC, 5e5 rays | 16 | 821.0 ± 9.0 | 817.0 ± 9.1 | −0.3σ |
| Test_SX `SPLITS=5`, 2e5 rays | 6 | 7.614 ± 0.046 ×10⁷ | 7.614 ± 0.045 ×10⁷ | 0.0σ |

The run-to-run scatter is the same in both loops, so exact SPLIT is as statistically efficient as the default loop.
Shorter seed sets for BNL_H8 had shown exact SPLIT low by up to 2.6σ. The 64-seed set shows that was chance.

**Error bars with SPLIT underestimate the real scatter**, because the copies of one ray are correlated. Over the seed
sets above, the true scatter was about 2.7× the reported ERR for BNL_H8 and about 6× for PSI_DMC, in the default loop
and in exact SPLIT alike. With today's FUNNEL SPLIT the factor is larger: BNL_H8 scattered by 3.7e-11 against a
reported 7.1e-12.

The FOM in step 0 uses the reported ERR. For modes with the same SPLIT semantics (a, b, exact SPLIT) the factor cancels
in a ratio. For FUNNEL's old SPLIT it doesn't, so the step-0 FOM for c and d on SPLIT instruments is too optimistic.
Measured by scatter, BNL_H8's "1.6×" for FUNNEL is about 0.5×.

## Checked on GPU

GH200, step 0 round 2 ([step0/](step0/README.md#result-gh200-december-2026)), 1e9 rays (1e8 for Test_SX), seed 1000:

| Instrument | Mode a: N | Exact SPLIT (f, g): N | Intensity, g against a | Speedup f | **Speedup g (+ atomic compaction)** |
|---|---|---|---|---:|---:|
| PSI_DMC | 1.947e8 | 1.947e8 | +0.4σ | 1.84× | **2.72×** |
| BNL_H8 | 2.560e7 | 2.559e7 | −1.2σ | 0.58× | **6.79×** |
| Test_SX `SPLITS` 1 / 5 / 10 | 1.0e8 / 5.0e8 / 1.0e9 | same | 0.0 / −0.5 / −1.1σ | 0.27–0.28× | 0.28–0.33× |
| Test_SX `order=1`, `SPLITS` 1 / 5 / 10 | 1.0e8 / 5.0e8 / 1.0e9 | same | 0.0σ | 0.30–0.76× | 0.54–1.13× |

- **Statistics:** exact SPLIT reproduces mode a's event counts, and the three `SPLITS` cases differ again.
- **Order independence:** f, f1, g and g1 give identical values per case. Each copy's seed comes from its own ray,
  so the order that atomic compaction leaves behind doesn't matter.
- **Compaction cost:** with the old compaction once per round, f is slower than mode a on BNL_H8. Atomic compaction
  (g) makes exact SPLIT pay off.
- **Test_SX `order=0`** stays slow in every FUNNEL mode. That is Single_crystal in the batched loop, not SPLIT.
