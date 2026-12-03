/* ts4_obj_add_named_if_absent_887C4AA0: when self->target (+0x1B0) has no entry named `name`, take the
 * lock at lbl_88D45A4C+0x154, bracket with the lbl_88D45AD4 begin/end calls,
 * create it through fn_881E7A80 (six words and a byte passed on), run
 * fn_887A1388(self, name) and return 1; otherwise drop the found reference
 * and return 0.
 * Levers: volatile release read (lwz r11 / lwarx r10 / mr r11,r10); the found
 * path written as the else of `if (h == 0)` with `r = 0` set just before the
 * test and `r = 1` set before the unlock vcall (li r30,1 / li r31,0 and two
 * epilogues).
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_obj_add_named_if_absent_887C4AA0=0x887C4AA0 --flags "/Oc"
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo26LkLock Q5sNmo26LkLock;
typedef struct Q5sNmo26LkLockVt { void *s0; void (*lock)(Q5sNmo26LkLock *l); void (*unlock)(Q5sNmo26LkLock *l); } Q5sNmo26LkLockVt;
struct Q5sNmo26LkLock { Q5sNmo26LkLockVt *vt; };
typedef struct Q5sNmo26LkSys { u8 pad[0x154]; Q5sNmo26LkLock lock; } Q5sNmo26LkSys;
typedef struct Q5sNmo26LkObj { u8 pad[0x1b0]; void *target; } Q5sNmo26LkObj;
extern Q5sNmo26LkSys *lbl_88D45A4C;
extern void *lbl_88D45AD4;
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern void *ts4_if_get_u32_off4_881E7948(void **out, void *t, char **name);
extern void ts4_if_atomic_interlocked_dec_881876D0(void *h);
extern u8 ts4_if_get_u8_off0_8873B7E8(void *x);
extern u8 ts4_if_get_u8_off0_886F2460(void *x);
extern void fn_881E7A80(void *t, char **name, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u8 g);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern void fn_887A1388(Q5sNmo26LkObj *self, const char *name);

u8 ts4_obj_add_named_if_absent_887C4AA0(Q5sNmo26LkObj *self, const char *name, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u8 g)
{
    char *s;
    void *h;
    Q5sNmo26LkSys *sys;
    void *x;
    u8 r;
    ts4_assign_text_from_c_string(&s, name);
    ts4_if_get_u32_off4_881E7948(&h, self->target, &s);
    ts4_str_release(*(char *volatile *)&s);
    r = 0;
    if (h == 0) {
    sys = lbl_88D45A4C;
    x = lbl_88D45AD4;
    sys->lock.vt->lock(&sys->lock);
    ts4_if_get_u8_off0_8873B7E8(x);
    ts4_assign_text_from_c_string(&s, name);
    fn_881E7A80(self->target, &s, a, b, c, d, e, f, g);
    ts4_call_seq_u32_off0_8819AD80(&s);
    fn_887A1388(self, name);
    ts4_if_get_u8_off0_886F2460(x);
    r = 1;
    sys->lock.vt->unlock(&sys->lock);
    } else
    ts4_if_atomic_interlocked_dec_881876D0(h);
    return r;
}
