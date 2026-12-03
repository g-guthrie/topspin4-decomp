/* nmo28 near miss for 0x8879C2A0 (fn_8879C2A0): 2 instructions off (lwz b@0x50 and lwz s.f0@0x60 swapped).
   check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo28_8879C2A0_nearmiss.c fn_8879C2A0=0x8879C2A0 --flags /Oc
   From nmo26 jp23 (7 off). Levers that helped: drop noalias on ts4_globals_swap_b_881E3E50 (puts the g load after subi/addi),
   copy s fields into block locals in order f8,fc,f4,f0. Tried without closing the last swap: all 24 local read orders, all 24
   store orders, volatile s / volatile b / volatile g (volatile b fixes order but recolours the release), release helper
   through char**, rep pointer computed before reads, struct-return swap (much worse), a/b and s declaration order. */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo26SgVal { int type; u32 reserved; double value; u8 payload[0x28]; } Q5sNmo26SgVal;
typedef struct Q5sNmo26SgArgs { u8 reserved[0x380]; Q5sNmo26SgVal *items; u32 count; } Q5sNmo26SgArgs;
typedef struct Q5sNmo26SgCtx { u8 reserved[0x10]; Q5sNmo26SgArgs *args; } Q5sNmo26SgCtx;
typedef struct Q5sNmo26SgSaved { u32 f0; u32 f4; u32 f8; float fc; } Q5sNmo26SgSaved;
typedef struct Q5sNmo26SgGlobals { u8 pad[0xac]; u32 fac; u32 fb0; u32 fb4; float fb8; } Q5sNmo26SgGlobals;
extern Q5sNmo26SgVal *g_ts4_default_script_value;
extern Q5sNmo26SgGlobals *lbl_88D41FC4;
extern __declspec(noalias) void fn_8818EB10(char **out, void *src);
extern Q5sNmo26SgSaved *ts4_globals_swap_b_881E3E50(Q5sNmo26SgSaved *out, Q5sNmo26SgCtx *src);

static Q5sNmo26SgVal *q5s_nmo26_sg_arg_at(Q5sNmo26SgArgs *a, u32 i)
{
    if (a->count > i)
        return &a->items[i];
    return *(Q5sNmo26SgVal *volatile *)&g_ts4_default_script_value;
}

u32 fn_8879C2A0(Q5sNmo26SgCtx *c)
{
    char *a;
    char *b;
    Q5sNmo26SgSaved s;
    Q5sNmo26SgGlobals *g;
    fn_8818EB10(&a, q5s_nmo26_sg_arg_at(c->args, 0)->payload);
    fn_8818EB10(&b, q5s_nmo26_sg_arg_at(c->args, 1)->payload);
    ts4_globals_swap_b_881E3E50((Q5sNmo26SgSaved *)&s, c);
    {
        u32 f8 = s.f8; float fc = s.fc; u32 f4 = s.f4; u32 f0 = s.f0;
        g = lbl_88D41FC4;
        g->fb8 = fc;
        g->fb4 = f8;
        g->fac = f4;
        g->fb0 = f0;
    }
    ts4_str_release(b);
    ts4_str_release(a);
    return 0;
}
