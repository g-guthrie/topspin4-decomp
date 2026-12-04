/* 0x8820B580: destructor of a named Lua-bound object (vtable lbl_880E9EF4):
 * unregister the name from the manager's registry (lbl_88D41FC4->+0x34),
 * run the inline clear() (drop ref +0x38, free buffer +0x40, reset list
 * +0x14 and Lua ref +0x18), then the member destructors (buffer, refs
 * +0x3c/+0x38, list, name string) and the base-class chain (member +0x0c,
 * vtable lbl_880E96D8, base +0x08, vtable lbl_880DD088).
 * Route: ltcg, /Oc. Name kept as fn_8820B580: fc_dtor_then_conditional_delete.c
 * calls it by that name.
 * Levers: the buffer field is an int read through an inline helper that takes
 * the field's address (`free_buf(q5s_nmo26_ld_word *pp)`, pointer test inside) - the outer
 * `self->buf40 != 0` gives cmpwi and the helper's reload becomes the
 * `clrrwi r4,r11,0` copy. The clear to 0 must also be written through pp
 * (`drop_buf`), or the next field load is scheduled above the store. */
#include "fam4_refstr.h"
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef int q5s_nmo26_ld_word;
#else
typedef long q5s_nmo26_ld_word;
#endif
typedef struct Q5sNmo26LdRef Q5sNmo26LdRef;
typedef struct Q5sNmo26LdObj {
    const void *vt;
    u32 f4;
    u32 base8;
    u32 member0c;
    char *name;
    u32 list14;
    u32 luaref18;
    u8 pad1c[0x1c];
    Q5sNmo26LdRef *ref38;
    Q5sNmo26LdRef *ref3c;
    q5s_nmo26_ld_word buf40;
} Q5sNmo26LdObj;
typedef struct Q5sNmo26LdMgr { u8 pad[0x34]; void *reg; } Q5sNmo26LdMgr;
extern const u8 lbl_880E9EF4[];
extern const u8 lbl_880E96D8[];
extern const u8 lbl_880DD088[];
extern Q5sNmo26LdMgr *lbl_88D41FC4;
extern void fn_881C53C0(void *reg, char **name);
extern void ts4_if_atomic_interlocked_dec_881876D0(Q5sNmo26LdRef *r);
extern void ts4_handler_run_node_881992A8(u32 z, void *p);
extern void ts4_if_call_seq_u32_off0_88200E58(u32 *list);
extern void ts4_lua_ref_reset_881B19A0(u32 *ref);
extern void ts4_if_call_seq_u32_off0_8820BE00(u32 *m);
extern void fn_881C88B0(u32 *b);

static __inline void q5s_nmo26_ld_free_buf(q5s_nmo26_ld_word *pp)
{
    if ((u8 *)*pp != 0)
        ts4_handler_run_node_881992A8(0, (u8 *)*pp);
}

static __inline void q5s_nmo26_ld_drop_buf(q5s_nmo26_ld_word *pp)
{
    q5s_nmo26_ld_free_buf(pp);
    *pp = 0;
}

void fn_8820B580(Q5sNmo26LdObj *self)
{
    self->vt = lbl_880E9EF4;
    fn_881C53C0(lbl_88D41FC4->reg, &self->name);
    if (self->ref38 != 0) {
        ts4_if_atomic_interlocked_dec_881876D0(self->ref38);
        self->ref38 = 0;
    }
    if (self->buf40 != 0) {
        q5s_nmo26_ld_drop_buf(&self->buf40);
    }
    ts4_if_call_seq_u32_off0_88200E58(&self->list14);
    ts4_lua_ref_reset_881B19A0(&self->luaref18);
    q5s_nmo26_ld_drop_buf(&self->buf40);
    if (self->ref3c != 0) {
        ts4_if_atomic_interlocked_dec_881876D0(self->ref3c);
        self->ref3c = 0;
    }
    if (self->ref38 != 0) {
        ts4_if_atomic_interlocked_dec_881876D0(self->ref38);
        self->ref38 = 0;
    }
    ts4_if_call_seq_u32_off0_88200E58(&self->list14);
    ts4_str_release(self->name);
    ts4_if_call_seq_u32_off0_8820BE00(&self->member0c);
    self->vt = lbl_880E96D8;
    fn_881C88B0(&self->base8);
    self->vt = lbl_880DD088;
}
