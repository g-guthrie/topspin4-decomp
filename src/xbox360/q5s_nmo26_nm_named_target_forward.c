/* ts4_obj_name_then_forward_887BCEB8: refresh the shared manager, optionally refresh the system
 * (mode == 1), then hand a refcounted copy of `name` to fn_887BCD80 and a
 * second copy plus six pass-through args to fn_881E7FB8 on self->target.
 * Lever: the release is written as ts4_str_release(*(char *volatile *)&t);
 * the plain form gives lwz r9/mfmsr r10/lwarx r11 (49 off).
 * Check: work/q5/tmp_nm/nmo26/chk.sh <src> ts4_obj_name_then_forward_887BCEB8=0x887BCEB8 --flags "/Oc"
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo26RtSys Q5sNmo26RtSys;
typedef struct Q5sNmo26RtSysVt { void *s[63]; void (*refresh)(Q5sNmo26RtSys *s); } Q5sNmo26RtSysVt;
struct Q5sNmo26RtSys { Q5sNmo26RtSysVt *vt; };
typedef struct Q5sNmo26RtObj { u8 pad[0x1b0]; void *target; u8 pad1b4[0x44]; u8 mode; } Q5sNmo26RtObj;
extern void *lbl_88D41FC4;
extern Q5sNmo26RtSys *lbl_88D41F80;
extern void fn_881EBA18(void *mgr);
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern void fn_887BCD80(Q5sNmo26RtObj *self, char **name);
extern void fn_881E7FB8(void *t, char **name, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f);

void ts4_obj_name_then_forward_887BCEB8(Q5sNmo26RtObj *self, const char *name, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f)
{
    fn_881EBA18(lbl_88D41FC4);
    if (self->mode == 1)
        lbl_88D41F80->vt->refresh(lbl_88D41F80);
    {
        char *t;
        ts4_assign_text_from_c_string(&t, name);
        fn_887BCD80(self, &t);
        ts4_str_release(*(char *volatile *)&t);
    }
    {
        char *t;
        ts4_assign_text_from_c_string(&t, name);
        fn_881E7FB8(self->target, &t, a, b, c, d, e, f);
        ts4_str_release(*(char *volatile *)&t);
    }
    fn_881EBA18(lbl_88D41FC4);
}
