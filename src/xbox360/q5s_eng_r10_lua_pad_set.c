/* eng r10: 0x881ED3F0 writes two numbers into the script globals table through a temporary
   LuaPlus-style object reference: key at names+0xF8 = pad index, key at names+0x118 = the +0x10 word
   of the pad record (-1 when there is none). */
#include "d3d_lua.h"

typedef struct Q5sEngLpsLink { struct Q5sEngLpsLink *next, *prev; } Q5sEngLpsLink;
typedef struct Q5sEngLpsOwner { Ts4LuaState *L; Q5sEngLpsLink used; } Q5sEngLpsOwner;
typedef struct Q5sEngLpsRef {
    Q5sEngLpsLink link;        /* +0x00 */
    Ts4LuaValue obj;           /* +0x08 */
    Q5sEngLpsOwner *owner;     /* +0x18 */
} Q5sEngLpsRef;
typedef struct Q5sEngLpsPadRec { char pad00[0x10]; int value; } Q5sEngLpsPadRec;
typedef struct Q5sEngLpsGlobal { char pad000[0x234]; void *pads; } Q5sEngLpsGlobal;
typedef struct Q5sEngLpsSelf {
    void *f00;
    char *names;               /* +0x04 key values at +0xF8 / +0x118 */
    char pad08[0x80];
    Q5sEngLpsOwner *owner;     /* +0x88 */
} Q5sEngLpsSelf;

extern Q5sEngLpsGlobal *lbl_88D45B1C;
void ts4_lua_ref_attach_881B18E0(Q5sEngLpsRef *r, Q5sEngLpsOwner *owner, Ts4LuaValue *v);
void ts4_lua_ref_reset_881B19A0(Q5sEngLpsRef *r);
void lua2_luaV_settable_8880D278(Ts4LuaState *L, Ts4LuaValue *t, Ts4LuaValue *key, Ts4LuaValue *val);
Q5sEngLpsPadRec *ts4_pad_record_find_88614938(void *pads, int index);

TS4_FORCEINLINE void q5s_eng_lps_set_number(Q5sEngLpsRef *r, Ts4LuaValue *key, int n)
{
    Ts4LuaValue v;
    v.u.n = (double)n;
    v.tt = 3;
    lua2_luaV_settable_8880D278(r->owner->L, &r->obj, key, &v);
}

TS4_FORCEINLINE int q5s_eng_lps_pad_value(int index)
{
    Q5sEngLpsPadRec *rec = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, index);
    return rec ? rec->value : -1;
}

void ts4_lua_pad_globals_set_881ED3F0(Q5sEngLpsSelf *self, int index)
{
    Q5sEngLpsRef ref;
    Q5sEngLpsOwner *owner = self->owner;
    Ts4LuaState *L = owner->L;
    ref.obj.tt = 0;
    ref.obj.u.p = 0;
    ts4_lua_ref_attach_881B18E0(&ref, owner, (Ts4LuaValue *)((char *)L + 0x48));
    q5s_eng_lps_set_number(&ref, (Ts4LuaValue *)(self->names + 0xf8), index);
    q5s_eng_lps_set_number(&ref, (Ts4LuaValue *)(self->names + 0x118), q5s_eng_lps_pad_value(index));
    ts4_lua_ref_reset_881B19A0(&ref);
}
