/* Derived from Lua 5.0.2 (MIT license, Copyright (C) 1994-2004 Tecgraf, PUC-Rio); see THIRD_PARTY_NOTICES.md. */
/* ltable.c number hashing and lookups (Swing_DLL.xex 0x888118D8 hashnum, 0x88811930 luaH_getnum, 0x88811A08
   getnum node variant, 0x88811B98 numuse, 0x88811D48 luaH_mainposition). LTCG /Oc.
   Levers (nmo37): the `n += 1` normaliser is a literal with src/xbox360/pp1_pool_primer.c as the last context
   (g_ts4_script_constants[15] gives fadd with the constant first); numuse needs the log2 callee
   (fk2_006.c) as flags(/Ob1) context so i/offset stay in r7/r8 across the call, and `int *__restrict narray`
   so t->node is hoisted after strength reduction (base in r31, offset induction, index-first reset add). */
#include "lua2.h"
#ifdef _MSC_VER
extern void *memcpy(void *d, const void *s, unsigned int n);
#pragma intrinsic(memcpy)
#else
#include <string.h>
#endif

#define Q5S_NMO37_MAXBITS 24
#define Q5S_NMO37_NUMINTS ((int)(sizeof(double) / sizeof(int)))
#define q5s_nmo37_sizenode(t) (1 << (t)->lsizenode)
#define q5s_nmo37_hashpow2(t, n) (&(t)->node[(n) & (q5s_nmo37_sizenode(t) - 1)])
#define q5s_nmo37_hashmod(t, n) (&(t)->node[(n) % ((q5s_nmo37_sizenode(t) - 1) | 1)])
#define q5s_nmo37_toobig(x) ((((x)-1) >> Q5S_NMO37_MAXBITS) != 0)

extern int ts4_if_addr_lbl_880C9758_888182A8(unsigned int x);                       /* luaO_log2 */
extern void lua2_computesizes_888117F0(int nums[], int ntotal, int *narray, int *nhash); /* computesizes */

/* hashnum: hash a number key (n + 1 avoids -0) by summing its two words. */
Node *lua2_hashnum_888118D8(const Table *t, double n)
{
    unsigned int a[Q5S_NMO37_NUMINTS];
    int i;
    n += 1;
    memcpy(a, &n, sizeof(a));
    for (i = 1; i < Q5S_NMO37_NUMINTS; i++) a[0] += a[i];
    return q5s_nmo37_hashmod(t, a[0]);
}

/* luaH_getnum */
const TValue *lua2_luaH_getnum_88811930(Table *t, int key)
{
    if (1 <= key && key <= t->sizearray)
        return &t->array[key - 1];
    else {
        double nk = (double)key;
        Node *n = lua2_hashnum_888118D8(t, nk);
        do {
            if (ttype(&n->i_key) == LUA2_TNUMBER && nvalue(&n->i_key) == nk)
                return &n->i_val;
            else n = n->next;
        } while (n);
        return &lbl_880C9748;
    }
}

/* LuaPlus: the hash node holding integer key `key`, or NULL (also NULL for keys in the array part). */
Node *lua2_luaH_getnumnode_88811A08(Table *t, int key)
{
    if (1 <= key && key <= t->sizearray)
        return 0;
    else {
        double nk = (double)key;
        Node *n = lua2_hashnum_888118D8(t, nk);
        do {
            if (ttype(&n->i_key) == LUA2_TNUMBER && nvalue(&n->i_key) == nk)
                return n;
            else n = n->next;
        } while (n);
        return 0;
    }
}

/* arrayindex: k when key is an integral number in [1, 2^24], else -1. */
static __inline int q5s_nmo37_arrayindex(const TValue *key)
{
    if (ttype(key) == LUA2_TNUMBER) {
        int k = (int)nvalue(key);
        if ((double)k == nvalue(key) && k >= 1 && !q5s_nmo37_toobig(k))
            return k;
    }
    return -1;
}

/* numuse: count array-part and hash-part uses per power-of-two slice, then computesizes. */
void lua2_numuse_88811B98(const Table *t, int *__restrict narray, int *nhash)
{
    int nums[Q5S_NMO37_MAXBITS + 1];
    int i, lg;
    int totaluse = 0;
    for (i = 0, lg = 0; lg <= Q5S_NMO37_MAXBITS; lg++) {
        int ttlg = 1 << lg;
        if (ttlg > t->sizearray) {
            ttlg = t->sizearray;
            if (i >= ttlg) break;
        }
        nums[lg] = 0;
        for (; i < ttlg; i++) {
            if (ttype(&t->array[i]) != LUA2_TNIL) {
                nums[lg]++;
                totaluse++;
            }
        }
    }
    for (; lg <= Q5S_NMO37_MAXBITS; lg++) nums[lg] = 0;
    *narray = totaluse;
    i = q5s_nmo37_sizenode(t);
    while (i--) {
        Node *n = &t->node[i];
        if (ttype(&n->i_val) != LUA2_TNIL) {
            int k = q5s_nmo37_arrayindex(&n->i_key);
            if (k >= 0) {
                nums[ts4_if_addr_lbl_880C9758_888182A8(k - 1) + 1]++;
                (*narray)++;
            }
            totaluse++;
        }
    }
    lua2_computesizes_888117F0(nums, totaluse, narray, nhash);
}

/* luaH_mainposition: wide strings (LuaPlus type 9) hash like strings. */
Node *lua2_luaH_mainposition_88811D48(const Table *t, const TValue *key)
{
    switch (ttype(key)) {
    case LUA2_TNUMBER: return lua2_hashnum_888118D8(t, nvalue(key));
    case LUA2_TSTRING:
    case LUA2_TWSTRING: return q5s_nmo37_hashpow2(t, tsvalue(key)->hash);
    case LUA2_TBOOLEAN: return q5s_nmo37_hashpow2(t, (u32)bvalue(key));
    case LUA2_TLIGHTUSERDATA: return q5s_nmo37_hashmod(t, (u32)(unsigned long)key->value.p);
    default: return q5s_nmo37_hashmod(t, (u32)(unsigned long)key->value.gc);
    }
}
