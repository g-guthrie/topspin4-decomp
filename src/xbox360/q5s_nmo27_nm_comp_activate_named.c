/* 0x882090A0: looks up the component named lbl_880E84E4 in the object at
 * self->blks[a->i].slots[a->j].obj; if absent and the global scan flag
 * (lbl_88D41FC4->+0xA8) is set, walks the object's component list for the
 * first one of class lbl_88C69578. A component of that class is then
 * activated with &a->arg: directly via fn_8820D9A8 when self->direct is set,
 * else through its virtual slot 0x5C.
 * Route: ltcg, /Oc. Sibling of fn_882091F8 (q5s_nmo25_nm_comp_attach_ref.c). */
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_ci_u32;
typedef unsigned char q5s_nmo27_ci_u8;
typedef struct Q5sNmo27CiObj Q5sNmo27CiObj;
typedef struct Q5sNmo27CiObjVt { char pad[0x5c]; void (*f5c)(Q5sNmo27CiObj *o, void *arg); } Q5sNmo27CiObjVt;
struct Q5sNmo27CiObj { Q5sNmo27CiObjVt *vt; char pad[0x14]; Q5sNmo27CiObj *next; };
typedef struct Q5sNmo27CiOwner { char pad[0x14]; Q5sNmo27CiObj *first; } Q5sNmo27CiOwner;
typedef struct Q5sNmo27CiSlot { q5s_nmo27_ci_u32 a; Q5sNmo27CiOwner *obj; } Q5sNmo27CiSlot;
typedef struct Q5sNmo27CiBlk { char pad[0x20]; Q5sNmo27CiSlot *slots; char pad24[0x2c - 0x24]; } Q5sNmo27CiBlk;
typedef struct Q5sNmo27CiSelf { char pad[0x4c]; Q5sNmo27CiBlk *blks; char pad50[0x94 - 0x50]; q5s_nmo27_ci_u8 direct; } Q5sNmo27CiSelf;
typedef struct Q5sNmo27CiArg { char pad[8]; q5s_nmo27_ci_u32 i, j; char arg[4]; } Q5sNmo27CiArg;
typedef struct Q5sNmo27CiG { char pad[0xa8]; q5s_nmo27_ci_u8 scan; } Q5sNmo27CiG;
extern Q5sNmo27CiG *lbl_88D41FC4;
extern const char lbl_880E84E4[];
extern const char lbl_88C69578[];
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern Q5sNmo27CiObj *ts4_name_list_find_881F68A0(void *list, char **name);
extern q5s_nmo27_ci_u8 ts4_loop_get_u32_off0_881CB498(void *c, const void *type);
extern void fn_8820D9A8(Q5sNmo27CiObj *c, void *arg);

void ts4_comp_activate_named_882090A0(Q5sNmo27CiSelf *self, Q5sNmo27CiArg *a)
{
    char *s;
    Q5sNmo27CiObj *c;
    Q5sNmo27CiOwner *obj = self->blks[a->i].slots[a->j].obj;
    ts4_assign_text_from_c_string(&s, lbl_880E84E4);
    c = ts4_name_list_find_881F68A0(obj, &s);
    ts4_str_release(s);
    if (!c && lbl_88D41FC4->scan) {
        for (c = obj->first; c; c = c->next)
            if (ts4_loop_get_u32_off0_881CB498(c, lbl_88C69578))
                break;
    }
    if (c && ts4_loop_get_u32_off0_881CB498(c, lbl_88C69578)) {
        if (self->direct)
            fn_8820D9A8(c, a->arg);
        else
            c->vt->f5c(c, a->arg);
    }
}
