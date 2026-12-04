/* nmo30 RESOLVED: 0x887CDF50 matches in src/xbox360/q5s_nmo30_nm_notif_cond.cpp (C++ class result returned by value,
 * stores out->n first, 4 pads). This draft is kept only for the notes below. */
/* nmo30 2026-12-03: 0x887CDF50 near miss, 4 off (LTCG, /Oc) with the 4 declaration pads below (was 8 off without).
 * Check: TS4_MATCHING_DIR=work/matching-b215 python3 tools/fn_check_ltcg.py <this> fn_887CDF50=0x887CDF50 --flags "/Oc"
 * Behaviour: looks up entry d->idx of the self-relative 0x134-byte table at d+0x35c (d = arg->+0x2c); if the entry
 * is free (+0x9c == 0) and its count (+0xa0) > 6, fills out {+0x18 idx, +0x1c 0, +0x20 count+1, +0x14 first word of
 * the self-relative name of entry idx in the 16-byte table at d+0x220} and returns code 0xBE9F8502 via the hidden
 * result pointer; else returns 0.
 * Blockers: (1) entry address: target adds (i*0x134 + &tab) + tab.off, every C form gives (tab.off + i*0x134) + &tab
 * (tried: inline helper, rel(p)[i], (T*)p+i then +off, u32 arithmetic, unsigned index, explicit p local, C++ RelPtr
 * template with operator[]). The C++ template form produced the separate `addi r9,d,0x35c` but kept the wrong add
 * order. (2) the 0xBE9F8502 code store is scheduled before the name-table adds (target: after); `__restrict` on the
 * result and moving the store did not fix it.
 * nmo30 update: 4 `int q5s_pad = 0` declaration pads fix blocker (1) (entry adds now match); 3 pads 25 off, others 8-9.
 * Remaining 4 off = blocker (2) only: `ori/stw code` lands before the two name-table adds (target: after, right before
 * the lwz of s->off). Tried with pad sweeps 0..8: name read via u32* local, via &s->off base, via inline getter, via
 * getter on q5s_k1_str(...) directly; code store via inline setter, via *(u32*)r; s index from out->idx; volatile read
 * of s->off; code store moved after the name store (then the load goes first, also 4 off); code store moved before the
 * out stores (25 off). */
typedef unsigned int u32;
typedef struct Q5sK1Ent { char pad0[0x9c]; u32 busy; u32 n; char pada4[0x134-0xa4]; } Q5sK1Ent;
typedef struct Q5sK1Str { int off; int pad[3]; } Q5sK1Str;
typedef struct Q5sK1Data { char pad0[0x220]; int str_off; char pad224[0x100]; int idx; char pad328[0x34]; int ent_off; } Q5sK1Data;
typedef struct Q5sK1Arg { char pad0[0x2c]; Q5sK1Data *d; } Q5sK1Arg;
typedef struct Q5sK1Out { char pad0[0x14]; u32 name; int idx; u32 zero; u32 n; } Q5sK1Out;
typedef struct Q5sK1Res { u32 code; } Q5sK1Res;
static __inline Q5sK1Ent *q5s_k1_ent(Q5sK1Data *d, int i) { int *p = &d->ent_off; return (Q5sK1Ent *)((char *)p + (i * (int)sizeof(Q5sK1Ent) + *p)); }
static __inline Q5sK1Str *q5s_k1_str(Q5sK1Data *d, int i) { int *p = &d->str_off; return (Q5sK1Str *)((char *)p + (i * (int)sizeof(Q5sK1Str) + *p)); }
void fn_887CDF50(Q5sK1Res *r, Q5sK1Arg *a, Q5sK1Out *out)
{
    int q5s_pad0 = 0, q5s_pad1 = 0, q5s_pad2 = 0, q5s_pad3 = 0;
    Q5sK1Data *d = a->d;
    int i = d->idx;
    Q5sK1Ent *e = q5s_k1_ent(d, i);
    u32 busy = e->busy;
    if (busy == 0) {
        u32 n = e->n;
        if (n > 6) {
            Q5sK1Str *s;
            out->idx = i;
            out->zero = busy;
            out->n = n + 1;
            s = q5s_k1_str(a->d, i);
            r->code = 0xBE9F8502;
            out->name = *(u32 *)((char *)s + s->off);
            return;
        }
    }
    r->code = 0;
}
