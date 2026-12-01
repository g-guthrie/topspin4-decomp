/* LuaPlus-style object reference: attach to an owner's used list and take a counted copy
 * of a value (eng subsystem, Q5S round 3; layout as q5s_eng_luaobj_reset.c). */
#include "d3d_lua.h"

typedef struct Ts4LuaRefLink {
    struct Ts4LuaRefLink *next;                  /* +0x0 */
    struct Ts4LuaRefLink *prev;                  /* +0x4 */
} Ts4LuaRefLink;

typedef struct Ts4LuaRefOwner {
    void *L;                                     /* +0x0 lua_State */
    Ts4LuaRefLink used;                          /* +0x4 list sentinel */
} Ts4LuaRefOwner;

typedef struct Ts4LuaRefNode {
    Ts4LuaRefLink link;                          /* +0x0 */
    Ts4LuaValue obj;                             /* +0x8 */
    Ts4LuaRefOwner *owner;                       /* +0x18 */
} Ts4LuaRefNode;

/* 0x881B18E0: link r at the front of owner's used list, then obj = *v with reference counting. */
void ts4_lua_ref_attach_881B18E0(Ts4LuaRefNode *r, Ts4LuaRefOwner *owner, Ts4LuaValue *v)
{
    Ts4LuaRefLink *head = &owner->used;
    void *L;
    r->owner = owner;
    r->link.next = head->next;
    head->next = &r->link;
    r->link.next->prev = &r->link;
    r->link.prev = head;
    L = r->owner->L;
    TS4_SETOBJ(L, &r->obj, v);
}
