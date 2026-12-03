/* 0x881D85C8: looks up the component named lbl_880E8530 in the object at
 * self->blks[id >> 16].slots[(short)id] (id = a->id). If absent and self->owner
 * is set, builds the path slot.name + lbl_880E8538 and resolves it through
 * the owner (ts4_call_seq_lbl_880E7704_881CF7A0), taking the found entry's object (+0x28). A
 * component of class lbl_88C697D0 then receives a new reference to a->ref via
 * fn_881F1668. Route: ltcg, /Oc. Sibling of fn_882091F8
 * (q5s_nmo25_nm_comp_attach_ref.c). */
#include "fam4_refstr.h"
typedef unsigned int q5s_nmo27_cp_u32;
typedef unsigned char q5s_nmo27_cp_u8;
typedef struct Q5sNmo27CpObj Q5sNmo27CpObj;
typedef struct Q5sNmo27CpRef { char pad[4]; long refs; } Q5sNmo27CpRef;
typedef struct Q5sNmo27CpSlot { char *name; void *obj; } Q5sNmo27CpSlot;
typedef struct Q5sNmo27CpBlk { char pad[0x20]; Q5sNmo27CpSlot *slots; char pad24[0x2c - 0x24]; } Q5sNmo27CpBlk;
typedef struct Q5sNmo27CpSelf { char pad[0x1c]; void *owner; char pad20[0x2c - 0x20]; Q5sNmo27CpBlk *blks; } Q5sNmo27CpSelf;
typedef struct Q5sNmo27CpArg { char pad[8]; int id; char pad0c[4]; Q5sNmo27CpRef *ref; } Q5sNmo27CpArg;
typedef struct Q5sNmo27CpFound { char pad[0x28]; Q5sNmo27CpObj *obj; } Q5sNmo27CpFound;
extern const char lbl_880E8530[];
extern const char lbl_880E8538[];
extern const char lbl_88C697D0[];
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern Q5sNmo27CpObj *ts4_name_list_find_881F68A0(void *list, char **name);
extern char **ts4_loop_get_u32_off0_881977B0(char **out, char **a, const char *b);
extern void fn_8818EB10(char **out, char **src);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern Q5sNmo27CpFound *ts4_call_seq_lbl_880E7704_881CF7A0(void *owner, char **path);
extern q5s_nmo27_cp_u8 ts4_loop_get_u32_off0_881CB498(void *c, const void *type);
extern void fn_881F1668(Q5sNmo27CpObj *c, Q5sNmo27CpRef **ref);

void ts4_comp_attach_ref_path_881D85C8(Q5sNmo27CpSelf *self, void *unused, Q5sNmo27CpArg *a)
{
    char *s;
    Q5sNmo27CpObj *c;
    int id = a->id;
    Q5sNmo27CpSlot *slot = &self->blks[id >> 16].slots[(short)id];
    void *obj = slot->obj;
    (void)unused;
    ts4_assign_text_from_c_string(&s, lbl_880E8530);
    c = ts4_name_list_find_881F68A0(obj, &s);
    ts4_str_release(s);
    if (!c) {
        void *owner = self->owner;
        Q5sNmo27CpFound *f;
        if (!owner)
            return;
        {
            char *t;
            fn_8818EB10(&s, ts4_loop_get_u32_off0_881977B0(&t, &self->blks[a->id >> 16].slots[(short)a->id].name, lbl_880E8538));
            ts4_call_seq_u32_off0_8819AD80(&t);
        }
        f = ts4_call_seq_lbl_880E7704_881CF7A0(owner, &s);
        if (f)
            c = f->obj;
        ts4_call_seq_u32_off0_8819AD80(&s);
        if (!c)
            return;
    }
    if (ts4_loop_get_u32_off0_881CB498(c, lbl_88C697D0)) {
        Q5sNmo27CpRef *r = a->ref;
        if (r)
            _InterlockedIncrement(&r->refs);
        fn_881F1668(c, &r);
    }
}
