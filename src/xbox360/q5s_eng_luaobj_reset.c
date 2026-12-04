/* LuaPlus-style object reference: a node of the state's used list holding one tagged value
 * (eng subsystem, Q5S round 3). */
#include "d3d_lua.h"

typedef struct Ts4LuaRef {
    struct Ts4LuaRef *next;                      /* +0x0 */
    struct Ts4LuaRef *prev;                      /* +0x4 */
    Ts4LuaValue obj;                             /* +0x8 */
    void **state;                                /* +0x18 owner; first word is the lua_State */
} Ts4LuaRef;

/* 0x881B19A0: unlink from the used list, release the held value and set it to nil. */
void ts4_lua_ref_reset_881B19A0(Ts4LuaRef *r)
{
    if (r->state) {
        Ts4LuaValue *o = &r->obj;
        void *L;
        r->prev->next = r->next;
        r->next->prev = r->prev;
        L = *r->state;
        TS4_RELEASE(L, o);
        o->tt = 0;
        o->u.p = 0;
    }
}
