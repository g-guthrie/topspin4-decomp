"""gdb script (python) for the input-latency audit, docs/port/input-and-latency.md s1.1.

Attach to a running native ts4 (rc2/rc3k build with symbols) and print, per hit, the time, the
function and the LWP of: pad driver, XamInputGetState wrapper, InputMapper, gameplay step, render
call and D3D swap. Detaches after LIMIT hits. Usage: gdb -p <ts4 pid> -batch -x gdb_input_order.py
"""
import gdb, time
gdb.execute("set pagination off"); gdb.execute("set print thread-events off")
for s in ("SIGSEGV","SIGBUS","SIGUSR1","SIGUSR2","SIGPIPE"):
    gdb.execute("handle %s nostop noprint pass" % s)
N = [0]; LIMIT = 400; t0 = time.monotonic()
class BP(gdb.Breakpoint):
    def __init__(self, sym, label):
        super().__init__(sym); self.label = label
    def stop(self):
        N[0] += 1
        print("HIT %.4f %s lwp=%d" % (time.monotonic() - t0, self.label, gdb.selected_thread().ptid[1]), flush=True)
        return N[0] >= LIMIT
for sym, lab in (("sub_888854B0","pad_driver"),("sub_88910F50","mapper"),("sub_886C1ED8","gameplay_step"),
                 ("sub_88295D00","d3d_swap"),("sub_8875EB68","present"),("sub_8857B170","xam_get_state")):
    BP(sym, lab)
gdb.execute("continue")
gdb.execute("delete")
gdb.execute("detach")
