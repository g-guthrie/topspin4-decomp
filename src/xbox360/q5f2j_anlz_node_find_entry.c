#include "host_compat.h"
/* Swing_DLL.xex 0x887F0CA0 (anlz): find the entry for a key in the node's self-relative entry table
 * (+0xE4, 0x14-byte entries, key at +0xC). For nodes of kind lbl_88C6BF50 three keys are first replaced by
 * their aliases. Matching entries are collected in a 16-slot on-stack list; one match is returned as is,
 * several are resolved with the global generator (root +0x228), none (or the root's null key +0x27C)
 * gives 0. Plain route.
 * Codegen notes: the list's 16-slot store is a struct copied from an uninitialised default (the memcpy of
 * 0x40 stack bytes); the entry key is copied into a one-word struct local before the compare (loads the
 * entry side first); the three alias keys are function-scope locals (distinct slots). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct Q5f2jFeKey { u32 v; } Q5f2jFeKey;
typedef struct Q5f2jFeEnt { u32 p0[3]; Q5f2jFeKey key; u32 p10; } Q5f2jFeEnt;
typedef struct Q5f2jFeTab { int rel; int count; } Q5f2jFeTab;
typedef struct Q5f2jFeSelf { char p0[0xc]; u32 kind; char p10[0xd4]; Q5f2jFeTab *tab; } Q5f2jFeSelf;
typedef struct Q5f2jFeRoot { char p0[0x228]; u32 rng; char p22c[0x50]; u32 null_key; } Q5f2jFeRoot;
typedef struct Q5f2jFeBuf { Q5f2jFeEnt *p[16]; } Q5f2jFeBuf;
typedef struct Q5f2jFeList { Q5f2jFeEnt **first; Q5f2jFeEnt **last; Q5f2jFeBuf buf; Q5f2jFeEnt **end; } Q5f2jFeList;
extern u32 lbl_88C6BF50;
extern Q5f2jFeRoot *lbl_88D45B1C;
u32 ts4_rng_next_mod_88607FB0(void *rng, u32 n);
Q5f2jFeEnt *fn_887F0CA0(Q5f2jFeSelf *self, const Q5f2jFeKey *key);
static __forceinline Q5f2jFeEnt *q5f2j_fe_begin(Q5f2jFeTab *t)
{
    Q5f2jFeEnt *r = 0;
    if (t->rel != -1) r = (Q5f2jFeEnt *)((char *)t + t->rel);
    return r;
}
static __forceinline Q5f2jFeEnt *q5f2j_fe_end(Q5f2jFeTab *t)
{
    Q5f2jFeEnt *r = 0;
    if (t->rel != -1) r = (Q5f2jFeEnt *)((char *)t + (t->count * sizeof(Q5f2jFeEnt) + t->rel));
    return r;
}
static __forceinline void q5f2j_fe_list_init(Q5f2jFeList *l)
{
    Q5f2jFeBuf init TS4_DEFAULT_STORAGE;
    l->buf = init;
    l->first = l->buf.p;
    l->last = l->buf.p;
    l->end = l->buf.p + 16;
}
static __forceinline u32 q5f2j_fe_pick(void *rng, u32 n) { return n != 0 ? ts4_rng_next_mod_88607FB0(rng, n) : 0; }

Q5f2jFeEnt *fn_887F0CA0(Q5f2jFeSelf *self, const Q5f2jFeKey *key)
{
    Q5f2jFeKey c, a, b;
    if (self->kind == lbl_88C6BF50) {
        u32 k = key->v;
        if (k == 0x860B340D) {
            a.v = 0xA009AB19;
            return fn_887F0CA0(self, &a);
        }
        if (k == 0x51BF825D) {
            b.v = 0x1FA1FDDF;
            return fn_887F0CA0(self, &b);
        }
        if (k == 0x56E69A09) {
            c.v = 0x4C1A4CEB;
            return fn_887F0CA0(self, &c);
        }
    }
    {
        Q5f2jFeTab *tab = self->tab;
        Q5f2jFeRoot *root;
        if (tab && key->v != (root = lbl_88D45B1C)->null_key) {
            Q5f2jFeList list;
            Q5f2jFeEnt *it;
            int n;
            q5f2j_fe_list_init(&list);
            for (it = q5f2j_fe_begin(tab); it != q5f2j_fe_end(self->tab); ++it) {
                Q5f2jFeKey k = it->key;
                if (key->v == k.v) {
                    *list.last = it;
                    list.last++;
                }
            }
            n = list.last - list.first;
            if (n == 1)
                return list.first[0];
            if ((u32)n > 1)
                return list.first[q5f2j_fe_pick(&root->rng, n)];
        }
    }
    return 0;
}
