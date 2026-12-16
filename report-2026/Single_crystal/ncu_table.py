"""Summary table of ncu reports: python3 ncu_table.py <dir of ncu_report.py> report.ncu-rep ...

Averages each metric over the profiled launches of a report. On macOS arm64 the
Nsight Compute app ships ncu_report.py but not the layout it expects: make a
folder X with X/extras/python -> links to the app's Contents/MacOS/python files,
and X/host/osx-a64 -> the app's Contents/MacOS, then pass X/extras/python.
"""
import sys, platform
if platform.machine() == 'arm64': platform.machine = lambda: 'aarch64'  # ncu_report knows only aarch64
sys.path.insert(0, sys.argv[1]); import ncu_report
M = [("time ms","gpu__time_duration.sum",1e-6),("regs","launch__registers_per_thread",1),
     ("max warps %","sm__maximum_warps_per_active_cycle_pct",1),("warps active %","sm__warps_active.avg.pct_of_peak_sustained_active",1),
     ("threads/inst","smsp__thread_inst_executed_per_inst_executed.ratio",1),("issue active %","smsp__issue_active.avg.pct_of_peak_sustained_active",1),
     ("inst Ginst","smsp__inst_executed.sum",1e-9),("stall wait","smsp__average_warps_issue_stalled_wait_per_issue_active.ratio",1),
     ("stall long sb","smsp__average_warps_issue_stalled_long_scoreboard_per_issue_active.ratio",1),
     ("stall branch","smsp__average_warps_issue_stalled_branch_resolving_per_issue_active.ratio",1),
     ("stall no inst","smsp__average_warps_issue_stalled_no_instruction_per_issue_active.ratio",1),
     ("local ld Minst","sass__inst_executed_local_loads",1e-6),("local st Minst","sass__inst_executed_local_stores",1e-6)]
rows=[]
for f in sys.argv[2:]:
    rg = ncu_report.load_report(f).range_by_idx(0)
    vals=[]
    for _,n,s in M:
        x=[rg.action_by_idx(k).metric_by_name(n).as_double() for k in range(rg.num_actions())]
        vals.append(sum(x)/len(x)*s)
    rows.append((f.split("/")[-1].replace(".ncu-rep",""),vals))
print("| metric | " + " | ".join(r[0] for r in rows) + " |"); print("|---|" + "---:|"*len(rows))
for i,(lab,_,_) in enumerate(M): print("| %s | %s |" % (lab, " | ".join("%.3g" % r[1][i] for r in rows)))
