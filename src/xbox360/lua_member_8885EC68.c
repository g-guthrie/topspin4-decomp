/* Swing_DLL.xex 0x8885EC68. Read the first Lua argument and dispatch
   the selected member with the two values at offsets 0x60 and 0x64. */
typedef unsigned long Word;
typedef struct lua_State lua_State;
extern double ts4_lua_tonumber_88822420(lua_State *state, int index);
extern volatile Word lbl_88D459E0;
extern Word ts4_member_field_addr_8883B318(Word owner, int index);
extern Word fn_8885E268(Word owner, Word left, Word right, Word member, Word flags);

int fn_8885EC68(Word unused, Word binding)
{
    Word object, context, owner, member, left;
    int index;
    (void)unused;
    object = *(volatile Word *)binding;
    context = *(volatile Word *)(object + 108);
    index = (int)ts4_lua_tonumber_88822420(*(lua_State *volatile *)context, 1);
    owner = lbl_88D459E0;
    member = ts4_member_field_addr_8883B318(owner, index);
    left = *(volatile Word *)(member + 96);
    fn_8885E268(owner, left, *(volatile Word *)(member + 100), member, 0);
    return 0;
}
