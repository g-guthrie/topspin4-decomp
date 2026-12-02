/* nearmiss: 2 off; target computes addi r3,r1,0x50 (call argument) before the first of eight zero stores of the
 * local time record, every candidate after. Blocker: scheduling choice not reachable from source; tried this round:
 * inline get_time(t) wrapper doing zero + call, loop zeroing (gives ctr loop), perm_auto 150 s -j 1 (88 candidates,
 * no gain) with context flags(/Ob1):src/xbox360/fam4_v_001.c + pp1_pool_primer.c, --include
 * ts4_call_seq_fn_88582018_88885388. Earlier tries are listed in drafts/me_886176F0_nearmiss.c.
 * nmo9 2026-12-02: still 2 off. Tried named pointer local (early/late decl, stores through it), {0,...} aggregate
 * initializer ({0} and memset give 23 off), C++ ctor (init-list and body), a zero helper returning its pointer used
 * as the call argument, /O1 and /Os (4 off), /Ob0 (2 off), plain route (2 off).
 * Swing_DLL.xex 0x886176F0: seed the RNG from the local clock: rng->lcg = second * minute, rng->x = ms. */
typedef struct Ts4LocalTime { int year, month, day_of_week, day, hour, minute, second, ms; } Ts4LocalTime;
typedef struct Rng { int seed; int x; int lcg; } Rng;
void ts4_call_seq_fn_88582018_88885388(Ts4LocalTime *t);
void fn_886176F0(Rng *r)
{
    Ts4LocalTime t;
    t.year = 0; t.month = 0; t.day_of_week = 0; t.day = 0; t.hour = 0; t.minute = 0; t.second = 0; t.ms = 0;
    ts4_call_seq_fn_88582018_88885388(&t);
    r->lcg = t.minute * t.second;
    r->x = t.ms;
}
