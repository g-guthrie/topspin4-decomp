/* Swing_DLL 0x886100F8: handle = {table sub-object at +0x58, fn_8860FA68(table, key, at->idx, 2, a, b)}. The call goes through an inline helper whose parameter order (idx before key) gives the target's argument-register moves; a direct call is 6 off. (nmo15) */
typedef unsigned int u32;
typedef struct Q5sNmo15InTab { char pad[0x58]; char sub[4]; } Q5sNmo15InTab;
typedef struct Q5sNmo15InSrc { u32 f0; Q5sNmo15InTab *t; } Q5sNmo15InSrc;
typedef struct Q5sNmo15InIdx { u32 f0; u32 idx; } Q5sNmo15InIdx;
typedef struct Q5sNmo15InOut { void *o; u32 idx; } Q5sNmo15InOut;
extern u32 fn_8860FA68(Q5sNmo15InTab *t, u32 key, u32 idx, u32 mode, u32 a, u32 b);

static __inline u32 q5s_nmo15_in_find(Q5sNmo15InTab *t, u32 idx, u32 key, u32 a, u32 b)
{
    return fn_8860FA68(t, key, idx, 2, a, b);
}

void ts4_table_find_handle_886100F8(Q5sNmo15InSrc *src, Q5sNmo15InIdx *at, Q5sNmo15InOut *out, u32 key, u32 b, u32 a)
{
    out->o = src->t->sub;
    out->idx = q5s_nmo15_in_find(src->t, at->idx, key, a, b);
}
