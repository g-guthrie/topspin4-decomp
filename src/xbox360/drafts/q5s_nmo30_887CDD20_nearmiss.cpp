/* nmo30 2026-12-03: 0x887CDD20 near miss, 1 off (LTCG, /Oc, no context).
 * Check: TS4_MATCHING_DIR=work/matching-b215 TS4_LTCG_SCRATCH=work/q5/tmp_nm python3 tools/fn_check_ltcg.py <this>
 *        fn_887CDD20=0x887CDD20 --flags "/Oc"
 * Behaviour: sibling of 0x887CDE98 (q5s_nmo30_nm_notif_cond.cpp): flag +0x32e or +0x32d set, n = entry +0x2c + entry
 * +0x38 (entry d->idx(+0x324) of the 0x134-byte self-relative table at d+0x35c) >= 10 and n % 5 == 0 -> fill out,
 * return 0x609F45EB.
 * Blocker: the target computes the entry address twice (`mr r7,r8` copy of the table offset, then
 * `add r8,r11,r8` = i*0x134 + off for the +0x2c read and `add r11,r7,r11` = off + i*0x134 for the +0x38 read).
 * We get `add r8,r8,r11` for the first one. 4 or 5 pads give this 1 off; pad location does not matter, only the
 * count. No effect: helper written `i*s + *p` vs `*p + i*s` (either helper, either read), sum order, `n +=`,
 * an entry local for one read, unsigned index for one read, d->idx re-read for one read, sum in an inline,
 * declaration order of locals. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sDeEnt { char pad0[0x2c]; u32 a; char pad30[8]; u32 b; char pad3c[0x134-0x3c]; } Q5sDeEnt;
typedef struct Q5sDeStr { int off; int pad[3]; } Q5sDeStr;
typedef struct Q5sDeData { char pad0[0x220]; int str_off; char pad224[0x324-0x224]; int idx; char pad328[0x32d-0x328]; u8 b32d; u8 b32e; char pad32f[0x35c-0x32f]; int ent_off; } Q5sDeData;
struct Q5sDeHnd { Q5sDeData *p; Q5sDeData *operator->() const { return p; } };
typedef struct Q5sDeArg { char pad0[0x2c]; Q5sDeHnd d; } Q5sDeArg;
typedef struct Q5sDeOut { char pad0[0x14]; u32 name; int idx; u32 zero; u32 n; } Q5sDeOut;
struct Q5sDeRes { u32 code; Q5sDeRes(u32 c) : code(c) {} };
static __inline Q5sDeHnd q5s_de_h(Q5sDeArg *a) { return a->d; }
static __inline Q5sDeEnt *q5s_de_ent(Q5sDeData *d, int i) { int *p = &d->ent_off; return (Q5sDeEnt *)((char *)p + (i * (int)sizeof(Q5sDeEnt) + *p)); }
static __inline Q5sDeEnt *q5s_de_ent2(Q5sDeData *d, int i) { int *p = &d->ent_off; return (Q5sDeEnt *)((char *)p + (*p + i * (int)sizeof(Q5sDeEnt))); }
static __inline Q5sDeStr *q5s_de_str(Q5sDeData *d, int i) { int *p = &d->str_off; return (Q5sDeStr *)((char *)p + (i * (int)sizeof(Q5sDeStr) + *p)); }
static __inline int q5s_de_ready(Q5sDeData *d) { return d->b32e || d->b32d; }
extern "C" Q5sDeRes fn_887CDD20(Q5sDeArg *a, Q5sDeOut *out)
{
    int q5s_pad0 = 0, q5s_pad1 = 0, q5s_pad2 = 0, q5s_pad3 = 0;
    if (q5s_de_ready(q5s_de_h(a).operator->())) {
        Q5sDeData *dd = q5s_de_h(a).operator->();
        int i = dd->idx;
        u32 n = q5s_de_ent2(dd, i)->b + q5s_de_ent2(dd, i)->a;
        if (n >= 10 && n % 5 == 0) {
            Q5sDeStr *s;
            out->n = n;
            out->idx = i;
            out->zero = 0;
            s = q5s_de_str(a->d.p, i);
            out->name = *(u32 *)((char *)s + s->off);
            return Q5sDeRes(0x609F45EB);
        }
    }
    return Q5sDeRes(0);
}
