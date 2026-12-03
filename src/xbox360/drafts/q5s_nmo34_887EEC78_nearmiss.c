/* nmo34 2026-12-03: nearmiss 1 off. Swing_DLL.xex 0x887EEC78 (LTCG /Oc): when the object is ready (+0x1bc set and
 * sub(+0x1dc)->vt slot 0x30 ok), take table = sub vt slot 0x4c(sub, 0) and hand the first 16-byte record whose key
 * (+0xc) equals the key argument (when non-zero) or the message key (+4) to fn_887EEA00(self, rec, msg).
 * Remaining: the message-key compare is cmplw cr6,r9,r11 in the target, cmplw r11,r9 here. Tried (q1-qf):
 * positive and negated if forms with both operand orders, key cached in a local, casts, *&m->key, separate ifs
 * with break, inline compare helper in both argument orders, !(a != b); perm_auto --targeted (979 candidates,
 * best 1). Check: fn_check_ltcg.py <this> ts4_nf_dispatch_887EEC78=0x887EEC78 --flags /Oc */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34NfRec { u32 w0, w4, w8; u32 key; } Q5sNmo34NfRec;
typedef struct Q5sNmo34NfArr { int rel; u32 n; } Q5sNmo34NfArr;
typedef struct Q5sNmo34NfSub Q5sNmo34NfSub;
typedef struct Q5sNmo34NfSubVt {
    void *s00[12];
    u8 (*ok)(Q5sNmo34NfSub *s);                          /* +0x30 */
    void *s34[6];
    Q5sNmo34NfArr *(*table)(Q5sNmo34NfSub *s, u32 i);    /* +0x4c */
} Q5sNmo34NfSubVt;
struct Q5sNmo34NfSub { const Q5sNmo34NfSubVt *vt; };
typedef struct Q5sNmo34NfMsg { u32 w0; u32 key; } Q5sNmo34NfMsg;
typedef struct Q5sNmo34NfSelf {
    u8 pad[0x1bc];
    u32 f1bc;               /* +0x1bc */
    u8 pad1c0[0x1dc - 0x1c0];
    Q5sNmo34NfSub sub;      /* +0x1dc */
} Q5sNmo34NfSelf;
extern void fn_887EEA00(Q5sNmo34NfSelf *self, Q5sNmo34NfRec *rec, Q5sNmo34NfMsg *m);
static __inline u8 q5s_nmo34_nf_ready(Q5sNmo34NfSelf *self)
{
    return self->f1bc != 0 && self->sub.vt->ok(&self->sub);
}
static __inline Q5sNmo34NfRec *q5s_nmo34_nf_begin(Q5sNmo34NfArr *a)
{
    Q5sNmo34NfRec *r = 0;
    if (a->rel != -1) r = (Q5sNmo34NfRec *)((char *)a + a->rel);
    return r;
}
static __inline Q5sNmo34NfRec *q5s_nmo34_nf_end(Q5sNmo34NfArr *a)
{
    Q5sNmo34NfRec *r = 0;
    if (a->rel != -1) r = (Q5sNmo34NfRec *)((char *)a + a->rel) + a->n;
    return r;
}
void ts4_nf_dispatch_887EEC78(Q5sNmo34NfSelf *self, Q5sNmo34NfMsg *m, u32 key)
{
    if (q5s_nmo34_nf_ready(self)) {
        Q5sNmo34NfArr *a = self->sub.vt->table(&self->sub, 0);
        Q5sNmo34NfRec *end = q5s_nmo34_nf_end(a);
        Q5sNmo34NfRec *r;
        for (r = q5s_nmo34_nf_begin(a); end != r; r++) {
            if ((!key || r->key != key) && m->key != r->key) continue;
            fn_887EEA00(self, r, m);
            return;
        }
    }
}
