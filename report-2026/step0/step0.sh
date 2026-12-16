#!/usr/bin/env bash
# Step 0 of ../RECIPE.md: separate launch size, batching and kernel size on one GPU node.
#
#   ./step0.sh setup     build McCode main + *.patch into a conda env (rerun after a patch is added)
#   ./step0.sh run       compile each mode, run every case REPS times -> results.csv
#   ./step0.sh summary   best rep per case and mode: time and FOM vs mode a -> fom.csv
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
MODES=${MODES:-}                     # run only these modes, e.g. MODES="c d1 e e1"; empty = all
COMPS_DIR=${COMPS_DIR:-}             # *.comp copied next to each instrument (override library ones); use its own WORK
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
  mm run -n "$ENVNAME" true 2>/dev/null || mm create -y -n "$ENVNAME" -c conda-forge mcstas cmake flex bison compilers ncrystal mcpl gsl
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
  git reset -q --hard "$MCCODE_REF"  # this worktree is step0's own: start clean, then apply in order
  for p in atomic kbreak split localcopy; do git apply "$HERE/$p.patch"; done
  python3 devel/bin/mccode-build-conda -m mcstas -b "$WORK/build"
  grep -q FUNNEL_KBREAK "$CONDA_PREFIX/bin/mcstas" && grep -q FUNNEL_EXACTSPLIT "$CONDA_PREFIX/bin/mcstas" &&
    grep -q FUNNEL_LOCALCOPY "$CONDA_PREFIX/bin/mcstas" ||
    die "installed mcstas is not the patched one"
  grep -q FUNNEL_ATOMIC "$MCSTAS/share/mccode-r.c" || die "installed mccode-r.c is not the patched one"
  echo "setup done: env $ENVNAME, McCode $MCCODE_REF + $(cd "$HERE" && echo *.patch)"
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
  echo "a128|--D1=-gpu=maxregcount:128|2147483647"                    # nvc register cap
  echo "b||$GL"
  echo "c|--funnel|$GL"
  for k in $KBREAKS; do echo "d$k|--funnel --D1=-DFUNNEL_KBREAK=$k|$GL"; done
  echo "e|--funnel --D2=-DFUNNEL_ATOMIC|$GL"                           # atomic compaction at SPLIT
  echo "e1|--funnel --D1=-DFUNNEL_KBREAK=1 --D2=-DFUNNEL_ATOMIC|$GL"
  echo "f|--funnel --D2=-DFUNNEL_EXACTSPLIT|$GL"                       # exact SPLIT N in rounds
  echo "f1|--funnel --D1=-DFUNNEL_KBREAK=1 --D2=-DFUNNEL_EXACTSPLIT|$GL"
  echo "g|--funnel --D2=-DFUNNEL_EXACTSPLIT --D3=-DFUNNEL_ATOMIC|$GL"  # exact SPLIT + atomic compaction
  echo "g1|--funnel --D1=-DFUNNEL_KBREAK=1 --D2=-DFUNNEL_EXACTSPLIT --D3=-DFUNNEL_ATOMIC|$GL"
  echo "h|--funnel --D1=-DFUNNEL_LOCALCOPY --D2=-DFUNNEL_EXACTSPLIT --D3=-DFUNNEL_ATOMIC|$GL"
  echo "h1|--funnel --D1=-DFUNNEL_LOCALCOPY\ -DFUNNEL_KBREAK=1 --D2=-DFUNNEL_EXACTSPLIT --D3=-DFUNNEL_ATOMIC|$GL"
  echo "h128|--funnel --D1=-DFUNNEL_LOCALCOPY\ -gpu=maxregcount:128 --D2=-DFUNNEL_EXACTSPLIT --D3=-DFUNNEL_ATOMIC|$GL"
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
      [ -z "$MODES" ] || [[ " $MODES " == *" $mode "* ]] || continue
      d="$WORK/runs/$name/$mode"; mkdir -p "$d"; cd "$d"
      cp "$src" .
      [ -z "$COMPS_DIR" ] || cp "$COMPS_DIR"/*.comp .
      if [ ! -x "$name.out" ]; then
        echo "== compile $name mode $mode"
        # -n0: compile only; first %Test case supplies the parameters
        # --cogen: always the patched code generator of this env, whatever mcrun's config says
        eval "set -- $flags"  # a backslash-escaped space keeps several flags in one --D
        mcrun $OPENACC "$@" --cogen="$CONDA_PREFIX/bin/mcstas" -c -y -n0 "$name.instr" $first > compile.log 2>&1 < /dev/null ||
          [ -x "$name.out" ] || die "compile failed, see $d/compile.log"
        grep -q FUNNEL_KBREAK "$name.c" && grep -q FUNNEL_ATOMIC "$name.c" && grep -q FUNNEL_EXACTSPLIT "$name.c" ||
          die "$d/$name.c was not generated from the patched McCode (rerun setup)"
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
  [ -f "$WORK/runs/results.csv" ] || die "no $WORK/runs/results.csv"
  # best rep per case and mode; FOM = (I/ERR)^2/t of the case's %Test monitor, so SPLIT
  # changes in statistics count. Writes fom.csv, prints a markdown table.
  python3 -I - "$WORK/runs" <<'EOF'
import csv, sys, os
d = sys.argv[1]; best = {}
for r in csv.DictReader(open(os.path.join(d, 'results.csv'))):
    k = (r['instr'], int(r['case']), r['mode'])
    if k not in best or float(r['seconds']) < best[k][0]:
        best[k] = (float(r['seconds']), r['rep'], r['test_monitor'].split('=')[0][:-2])
modes = lambda m: (m[0], int(m[1:] or 0))
out = []
for (i, c, m), (t, rep, mon) in best.items():
    I = E = N = float('nan')
    for line in open(os.path.join(d, i, m, f'case{c}_rep{rep}.log')):
        if line.startswith(f'Detector: {mon}_I='):
            v = dict(x.split('=') for x in line.split()[1:4])
            I, E, N = (float(v[mon + s]) for s in ('_I', '_ERR', '_N'))
    out.append([i, c, m, t, I, E, N, (I / E) ** 2 / t if E > 0 else float('nan')])
order = []
for r in out:
    if (r[0], r[1]) not in order: order.append((r[0], r[1]))
out.sort(key=lambda r: (order.index((r[0], r[1])), modes(r[2])))
ref = {(r[0], r[1]): r for r in out if r[2] == 'a'}
with open(os.path.join(d, 'fom.csv'), 'w', newline='') as f:
    w = csv.writer(f); w.writerow(['instr', 'case', 'mode', 'seconds', 'I', 'ERR', 'N', 'time_vs_a', 'fom_vs_a'])
    print('| instr | case | mode | best s | ERR/I | N | time vs a | FOM vs a |\n|---|---|---|---|---|---|---|---|')
    for r in out:
        a = ref.get((r[0], r[1])); ts = a[3] / r[3] if a else float('nan'); fs = r[7] / a[7] if a else float('nan')
        w.writerow(r[:7] + [f'{ts:.3f}', f'{fs:.3f}'])
        print(f'| {r[0]} | {r[1]} | {r[2]} | {r[3]:.2f} | {r[5]/r[4]:.2e} | {r[6]:.3g} | {ts:.2f} | {fs:.2f} |')
EOF
}

case "${1:-}" in
  setup) setup ;;
  run) run ;;
  summary) summary ;;
  *) sed -n '2,10p' "$0"; exit 1 ;;
esac
