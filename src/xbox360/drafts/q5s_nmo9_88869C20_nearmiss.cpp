/* nmo11 2026-12-02: still 6 off (vt late, after mr r4,r30). Also tried: LTCG with the event ctor/dtor as inline C++ members, a polymorphic event class (vptr from a virtual dtor), and the hash/vt stores moved to the call site. All gave 6. This looks like the same family as 8878DC68 and 8886AD70. */
/* nearmiss: 6 off; blocker: scheduling. After the event ctor (fn_88617D88), the target materializes the hash
 * 0x23000513 (lis r10/ori r30) before the vt lbl_880F8188 (lis r11/subi r28), and stores the vt after `mr r4,r30`.
 * Mine emits the vt lis/addi and its stw first (the ctor's vt store is in source order).
 * Function 0x88869C20 (0x104): count down +0x10; at zero, post event 0x23000513 to target +0x14, with text either from
 * 88868E78 (when b18 == 1) or from 887EF650(lbl_88D45A04, +0xc, arg). Returns +0x10 > 0.
 * Check: fn_check_ltcg --flags /Oc --context pp1_pool_primer.c (also tried --context cx30_core_c.c: 6).
 * nmo9 2026-12-02. Tried:
 *   - a hash local before the event (6);
 *   - a hash local after the event, plus a w14 local (6);
 *   - a volatile vt store in the ctor (6);
 *   - a one-word struct hash passed by value (10);
 *   - a forceinline query method on the event (6);
 *   - a ctor that stores through fn_88617D88's return value (7).
 * Same event family as the 887ED9F0 near-miss (register/scheduling order around the 880F8188 vt). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" {
void fn_88617D88(void *self);
void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
u8 fn_886146B0(void *ev, u32 hash, u32 arg);
void fn_8862B028(void *ev, const char *text, u32 hash, u32 arg);
void ts4_destroy_owned_object(void *p);
void fn_88864EF8(void *t);
void fn_8816D1A8(void *t);
void fn_887EF650(void *mgr, u32 id, u32 arg, void *out);
extern char lbl_880F8188[];
extern void *lbl_88D45A04;
}
struct Q5sNmo9CdEv {
    void *vt; char pad4[0x1c];
    __forceinline Q5sNmo9CdEv() { fn_88617D88(this); vt = lbl_880F8188; }
    __forceinline ~Q5sNmo9CdEv() { vt = lbl_880F8188; ts4_if_call_seq_lbl_880F7EE4_88617D28(this); }
};
struct Q5sNmo9CdName {
    char *p; char pad4[0xc];
    __forceinline ~Q5sNmo9CdName() { fn_88864EF8(this); ts4_destroy_owned_object(p); }
};
struct Q5sNmo9CdText {
    char *p; char pad4[0xc];
    __forceinline Q5sNmo9CdText() { fn_8816D1A8(this); }
    __forceinline ~Q5sNmo9CdText() { ts4_destroy_owned_object(p); }
};
struct Q5sNmo9CdObj {
    char pad0[0xc];
    u32 id;
    int count;
    u32 w14;
    u8 b18;
};
extern "C" void fn_88868E78(Q5sNmo9CdName *out, Q5sNmo9CdObj *self);
extern "C" int ts4_countdown_post_88869C20(Q5sNmo9CdObj *self, u32 arg)
{
    if (self->count > 0 && --self->count == 0) {
        Q5sNmo9CdEv ev;
        if (fn_886146B0(&ev, 0x23000513u, self->w14)) {
            if (self->b18 == 1) {
                Q5sNmo9CdName n;
                fn_88868E78(&n, self);
                fn_8862B028(&ev, n.p, 0x23000513u, self->w14);
            } else {
                void *mgr = lbl_88D45A04;
                Q5sNmo9CdText t;
                fn_887EF650(mgr, self->id, arg, &t);
                fn_8862B028(&ev, t.p, 0x23000513u, self->w14);
            }
        }
    }
    return self->count > 0;
}
