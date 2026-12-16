# Exact `SPLIT N` in FUNNEL: investigation

*December 2026. Investigation only, nothing is implemented. Line numbers are for McCode `main` at `8fdd1c191`.*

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

FUNNEL has no JUMP and no pass loop, so a ray only moves forward. The instrument splits into *segments* at its
SPLIT components, and each SPLIT becomes a host loop over rounds. Nested SPLITs nest those loops. The code generator
would emit one host function per SPLIT, each running the segment that follows it:

```c
/* segment after SPLIT s: on entry, particles[0:L] are the live rays arriving at component s */
static void funnel_after_split_s(_class_particle *particles, long L, ...) {
  if (L == 0) return;
  memcpy-on-device(save_s[0:L], particles[0:L]);       /* state at the SPLIT, one save buffer per SPLIT */
  long N = SplitS_s;                                    /* the instrument's own SPLIT expression */
  long per = max(1, C / L);                             /* copies that fit in one round */
  for (long done = 0; done < N; done += per) {
    long m = min(per, N - done);
    expand(particles, save_s, L, m, done, N);           /* copy j of ray i -> slot j*L+i, p /= N, own seed */
    /* kernels for components s .. (next SPLIT - 1), unchanged from today's FUNNEL emission */
    long L2 = compact(particles, m*L);                  /* sort_absorb_last with flag_split = 0 */
    funnel_after_split_s2(particles, L2, ...);          /* next SPLIT, or nothing after the last segment */
  }
}
```

**Details:**
- **Weights:** each copy gets `p/N`, exactly as in the default loop.
- **RNG:** copy 0 keeps the ray's own random state. Copy j > 0 is reseeded from a hash of `_uid`, the SPLIT component
  index and j. That makes the result independent of the buffer size, rounds and ray order. It is a numerical change
  compared with the default loop, where copy j continues copy j − 1's stream, so it has to be flagged and validated by
  statistics.
- **Rounds:** `ceil(L·N / C)` per SPLIT per batch. When few rays survive to the SPLIT, that is a single round.
  The cost is the segment's kernel launches per round, plus one expand and one compaction.
- **Memory:** one save buffer of C rays per SPLIT, as estimated for MULTIKERNEL in [RECIPE.md §5](RECIPE.md#5-costs-and-limits).
- **Unchanged:** CPU-only sections inside a segment, monitors (they accumulate inside the kernels), GROUP, and the
  kernel breaks from `kbreak.patch`.
- **Compaction cost:** compaction runs once per round instead of once per SPLIT. This is where `atomic.patch`
  (see [step0/](step0/README.md)) matters.

**Effort:** a restructured `cogen_rt_funnel()` that emits a host function per SPLIT, instead of one linear function,
plus a small `expand()` helper in `mccode-r.c`. The kernel bodies themselves don't change.

## How to validate

- Rerun step 0 modes a and c on PSI_DMC, BNL_H8 and all six Test_SX cases.
- The detector event count N should match mode a within statistics, and the monitor values should agree within error
  bars.
- The three Test_SX `SPLITS` cases must differ again, as they do in mode a.
- Only then does run time compare fairly with mode a. FOM should come out at least as good.
