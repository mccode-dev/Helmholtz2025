#!/usr/bin/env bash
# Step 0 of ../RECIPE.md: separate launch size, batching and kernel size on one GPU node.
#
#   ./step0.sh setup     build McCode main + kbreak.patch into a conda env (once)
#   ./step0.sh run       compile each mode, run every case REPS times -> results.csv
#   ./step0.sh summary   best time per case and mode, speedup vs mode a
#
# Needs: Linux with an NVIDIA GPU, micromamba (or conda), NVHPC (nvc).
# Run setup WITHOUT NVHPC loaded (McStas does not build with nvc loaded), then load NVHPC for run.
# Settings below can be overridden from the environment, e.g. SCALE=0.01 ./step0.sh run
set -euo pipefail

HERE=$(cd "$(dirname "$0")" && pwd)
WORK=${WORK:-$PWD/step0-work}        # everything is written here
ENVNAME=${ENVNAME:-mccode-step0}
MCCODE_REF=${MCCODE_REF:-8fdd1c191}  # main the recipe was written against
MCCODE_SRC=${MCCODE_SRC:-$HERE/../../../McCode}  # local McCode next to Helmholtz2025, if any
SEED=${SEED:-1000}
REPS=${REPS:-3}
GL=${GL:-1e6}                        # --gpu_innerloop for modes b, c, d*
SCALE=${SCALE:-1}                    # multiplies every ncount; try 0.01 first
KBREAKS=${KBREAKS:-"1 3 10"}
OPENACC=${OPENACC---openacc}            # OPENACC= gives a CPU dry run (FUNNEL modes then fall back to default)

# instrument (relative to examples/) and ncount; cases come from its %Test lines
CASES=${CASES:-"ILL/ILL_H22 1e9
PSI/PSI_DMC 1e9
Tests_samples/Test_SX 1e8
Templates/Tomography 1e8
Templates/mini 1e9
Templates/templateNMX 1e8
BNL/BNL_H8 1e9"}

die() { echo "ERROR: $*" >&2; exit 1; }
mm() { if command -v micromamba >/dev/null; then micromamba "$@"; else conda "$@"; fi; }

activate() {
  if command -v micromamba >/dev/null; then eval "$(micromamba shell hook -s bash)"; micromamba activate "$ENVNAME"
  else eval "$(conda shell.bash hook)"; conda activate "$ENVNAME"; fi
  export MCSTAS=$CONDA_PREFIX/share/mcstas/resources
  command -v mcrun >/dev/null || die "mcrun not in env $ENVNAME (run setup)"
}

setup() {
  mkdir -p "$WORK"
  ! command -v nvc >/dev/null || die "nvc is on PATH: run setup before loading NVHPC (e.g. module unload nvhpc)"
  mm create -y -n "$ENVNAME" -c conda-forge mcstas cmake flex bison compilers ncrystal mcpl gsl
  activate
  if [ ! -d "$WORK/McCode" ]; then
    if git -C "$MCCODE_SRC" rev-parse --git-dir >/dev/null 2>&1; then
      # worktree of the local checkout: its own branch and files stay untouched
      git -C "$MCCODE_SRC" cat-file -e "$MCCODE_REF^{commit}" 2>/dev/null || git -C "$MCCODE_SRC" fetch origin
      git -C "$MCCODE_SRC" worktree add --detach "$WORK/McCode" "$MCCODE_REF"
    else
      git clone https://github.com/mccode-dev/McCode.git "$WORK/McCode"
    fi
  fi
  cd "$WORK/McCode"
  git checkout -q "$MCCODE_REF"
  git apply --reverse --check "$HERE/kbreak.patch" 2>/dev/null || git apply "$HERE/kbreak.patch"  # skip if applied
  python3 devel/bin/mccode-build-conda -m mcstas -b "$WORK/build"
  grep -q FUNNEL_KBREAK "$CONDA_PREFIX/bin/mcstas" || die "installed mcstas is not the patched one"
  echo "setup done: env $ENVNAME, McCode $MCCODE_REF + kbreak.patch"
}

# %Test cases of an instrument, one per line: "monitor|name=value ..." (monitor from "Detector: X_I=...")
tests_of() {
  grep -E '^\* *%Test:' "$1" | sed -e 's/^\* *%Test://' |
    awk '{ split($0, h, "Detector:"); split(h[2], m, "="); gsub(/ /, "", m[1]); n=split(h[1], t, " ")
           s=""; for (i=1;i<=n;i++) if (t[i] ~ /=/ && t[i] !~ /^-/) s=s" "t[i]; print m[1] "|" s }'
}

# mode -> "mcrun compile flags|gpu_innerloop"
modes() {
  echo "a||2147483647"
  echo "b||$GL"
  echo "c|--funnel|$GL"
  for k in $KBREAKS; do echo "d$k|--funnel --D1=-DFUNNEL_KBREAK=$k|$GL"; done
}

run() {
  activate
  command -v nvc >/dev/null || [ -z "$OPENACC" ] || die "nvc not on PATH: load NVHPC before run"
  mkdir -p "$WORK/runs"; cd "$WORK/runs"
  { nvidia-smi -L; nvc --version | head -2; } > gpu.txt 2>&1 || true; mcrun --version >> gpu.txt 2>&1 || true
  [ -f results.csv ] || echo "instr,case,mode,gpu_innerloop,ncount,rep,seconds,test_monitor" > results.csv
  echo "$CASES" | while read -r rel n; do
    name=$(basename "$rel")
    src=$MCSTAS/examples/$rel/$name.instr
    [ -f "$src" ] || die "missing $src"
    ncount=$(awk -v n="$n" -v s="$SCALE" 'BEGIN{printf "%.0f", n*s}')
    first=$(tests_of "$src" | head -1 | cut -d'|' -f2)
    modes | while IFS='|' read -r mode flags gl; do
      d="$WORK/runs/$name/$mode"; mkdir -p "$d"; cd "$d"
      cp "$src" .
      if [ ! -x "$name.out" ]; then
        echo "== compile $name mode $mode"
        # -n0: compile only; first %Test case supplies the parameters
        mcrun $OPENACC $flags -c -y -n0 "$name.instr" $first > compile.log 2>&1 < /dev/null ||
          [ -x "$name.out" ] || die "compile failed, see $d/compile.log"
      fi
      c=0
      tests_of "$src" | while IFS='|' read -r mon parms; do
        c=$((c+1))
        for r in $(seq 1 "$REPS"); do
          out="case${c}_rep$r"; rm -rf "$out"
          t0=$(date +%s.%N)
          ./"$name.out" -y -n "$ncount" -s "$SEED" --gpu_innerloop="$gl" -d "$out" $parms > "$out.log" 2>&1 < /dev/null ||
            { echo "run failed: $d/$out.log"; continue; }
          t1=$(date +%s.%N)
          sec=$(awk -v a="$t0" -v b="$t1" 'BEGIN{printf "%.2f", b-a}')
          det=$(grep -m1 "^Detector: $mon=" "$out.log" | awk '{print $2}' || true)
          echo "$name,$c,$mode,$gl,$ncount,$r,$sec,$det" >> "$WORK/runs/results.csv"
          echo "$name case $c mode $mode rep $r: $sec s  $det"
        done
      done
      cd "$WORK/runs"
    done
  done
  echo "results: $WORK/runs/results.csv"
}

summary() {
  f="$WORK/runs/results.csv"; [ -f "$f" ] || die "no $f"
  # best time per instr/case/mode, then speedup against mode a of the same case
  awk -F, 'NR>1 { k=$1" "$2" "$3; if (!(k in t) || $7+0 < t[k]) t[k]=$7+0 } END { for (k in t) print k, t[k] }' "$f" |
    sort -k1,1 -k2,2n -k3,3 |
    awk '{ if ($3=="a") a[$1" "$2]=$4; r[NR]=$0; key[NR]=$1" "$2; s[NR]=$4 }
         END { printf "%-14s %4s %-5s %10s %8s\n", "instr", "case", "mode", "best_s", "vs_a"
               for (i=1;i<=NR;i++) { split(r[i], x, " "); v=(key[i] in a && s[i]>0) ? sprintf("%.2fx", a[key[i]]/s[i]) : "-"
                 printf "%-14s %4s %-5s %10.2f %8s\n", x[1], x[2], x[3], s[i], v } }'
}

case "${1:-}" in
  setup) setup ;;
  run) run ;;
  summary) summary ;;
  *) sed -n '2,10p' "$0"; exit 1 ;;
esac
