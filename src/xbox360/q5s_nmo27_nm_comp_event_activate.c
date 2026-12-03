/* 0x881D83C8: script/component event handler. Resolve the slot named by the
 * event id (block id>>16, slot (short)id), find the component named
 * lbl_880E84E4 via ts4_name_list_find_881F68A0; failing that, look it up by
 * the slot name joined with lbl_880E84EC on the owner (ts4_call_seq_lbl_880E7704_881CF7A0, ->obj at +0x28);
 * failing that and when the engine search flag (+0xA8) is set, scan the
 * node's component chain for one of type lbl_88C69578. Activate the found
 * component with the event data: directly through fn_8820D9A8 when
 * self->direct is set, else through vtable slot +0x5C; log via
 * ts4_log_channel_printf_8818A768 when the component has the wrong type.
 * Route: ltcg, /Oc, context src/xbox360/q5s_cont_r13_log_printf.c (frame 0xb0).
 * Lever: the vtable slot takes the event data too (void (*)(obj, data)); with
 * a one-argument slot the `addi r4,r28,0xc` sinks below the direct test
 * (3 off).
 * Check: work/q5/tmp_nm/nmo27/chk.sh <src> ts4_comp_event_activate_881D83C8=0x881D83C8 --flags /Oc --context src/xbox360/q5s_cont_r13_log_printf.c
 */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo27CsObj Q5sNmo27CsObj;
typedef struct Q5sNmo27CsVt { char pad[0x5c]; void (*activate)(Q5sNmo27CsObj *c, void *data); } Q5sNmo27CsVt;
struct Q5sNmo27CsObj { Q5sNmo27CsVt *vt; char pad4[0x14]; Q5sNmo27CsObj *next; };
typedef struct Q5sNmo27CsNode { char pad[0x14]; Q5sNmo27CsObj *first; } Q5sNmo27CsNode;
typedef struct Q5sNmo27CsSlot { char *name; Q5sNmo27CsNode *obj; } Q5sNmo27CsSlot;
typedef struct Q5sNmo27CsBlk { char pad[0x20]; Q5sNmo27CsSlot *slots; char pad24[0x2c - 0x24]; } Q5sNmo27CsBlk;
typedef struct Q5sNmo27CsSelf { char pad[0xc]; const char *name; char pad10[0x1c - 0x10]; void *owner; char pad20[0x2c - 0x20]; Q5sNmo27CsBlk *blks; char pad30[0x70 - 0x30]; u8 direct; } Q5sNmo27CsSelf;
typedef struct Q5sNmo27CsArg { char pad[8]; int id; char data[4]; } Q5sNmo27CsArg;
typedef struct Q5sNmo27CsFound { char pad[0x28]; Q5sNmo27CsObj *obj; } Q5sNmo27CsFound;
typedef struct Q5sNmo27CsEng { char pad[0xa8]; u8 search; } Q5sNmo27CsEng;
extern const char lbl_880E84E4[];
extern const char lbl_880E84EC[];
extern const char lbl_880E84F4[];
extern const char lbl_88C69578[];
extern char lbl_88D48864[];
extern Q5sNmo27CsEng *lbl_88D41FC4;
extern void ts4_assign_text_from_c_string(char **dst, const char *src);
extern Q5sNmo27CsObj *ts4_name_list_find_881F68A0(void *list, char **name);
extern char **ts4_loop_get_u32_off0_881977B0(char **out, char **a, const char *b);
extern void fn_8818EB10(char **out, char **src);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern Q5sNmo27CsFound *ts4_call_seq_lbl_880E7704_881CF7A0(void *owner, char **path);
extern u8 ts4_loop_get_u32_off0_881CB498(void *c, const void *type);
extern void fn_8820D9A8(Q5sNmo27CsObj *c, void *data);
extern void ts4_log_channel_printf_8818A768(void *ch, const char *fmt, ...);

void ts4_comp_event_activate_881D83C8(Q5sNmo27CsSelf *self, void *unused, Q5sNmo27CsArg *a)
{
    char *s;
    Q5sNmo27CsObj *c;
    int id = a->id;
    Q5sNmo27CsSlot *slot = &self->blks[id >> 16].slots[(short)id];
    Q5sNmo27CsNode *obj = slot->obj;
    (void)unused;
    ts4_assign_text_from_c_string(&s, lbl_880E84E4);
    c = ts4_name_list_find_881F68A0(obj, &s);
    ts4_str_release(s);
    if (!c) {
        void *owner = self->owner;
        if (owner) {
            Q5sNmo27CsFound *f;
            {
                char *t;
                fn_8818EB10(&s, ts4_loop_get_u32_off0_881977B0(&t, &self->blks[a->id >> 16].slots[(short)a->id].name, lbl_880E84EC));
                ts4_call_seq_u32_off0_8819AD80(&t);
            }
            f = ts4_call_seq_lbl_880E7704_881CF7A0(owner, &s);
            if (f)
                c = f->obj;
            ts4_call_seq_u32_off0_8819AD80(&s);
        }
        if (!c) {
            if (!lbl_88D41FC4->search)
                return;
            for (c = obj->first; c; c = c->next)
                if (ts4_loop_get_u32_off0_881CB498(c, lbl_88C69578))
                    break;
            if (!c)
                return;
        }
    }
    if (ts4_loop_get_u32_off0_881CB498(c, lbl_88C69578)) {
        if (self->direct)
            fn_8820D9A8(c, a->data);
        else
            c->vt->activate(c, a->data);
    } else {
        ts4_log_channel_printf_8818A768(lbl_88D48864, lbl_880E84F4, self->name);
    }
}
