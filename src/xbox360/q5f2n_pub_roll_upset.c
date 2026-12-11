/*
 * Swing_DLL.xex 0x888E3D78 (pub, 0x274, LTCG /Oc): rolls the outcome flag of a two-sided entry.
 * Looks both sides' players up in the global table (hash 0x00DEEEF6), maps the difference of the
 * sides' kinds and of the players' +0xA8 values through two {lo, hi, row} range tables, reads the
 * percent threshold lbl_88C6D048[row_kind * 5 + row_level] and compares a 1..100 roll of the
 * global generator against it.  state->result (+0xD8) = roll > threshold; state->done (+0xD6) = 1.
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
#include "ga3_types.h"
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned long long u64;
typedef struct Q5f2nRuKey { u32 kind; u32 value; u32 count; } Q5f2nRuKey;
typedef struct Q5f2nRuHandle { u32 node; u32 offset; u32 extra; } Q5f2nRuHandle;
typedef struct Q5f2nRuRec { char pad[0xa8]; int level; } Q5f2nRuRec;
typedef struct Q5f2nRuTable Q5f2nRuTable;
typedef struct Q5f2nRuRange { int lo; int hi; int row; } Q5f2nRuRange;
typedef struct Q5f2nRuSide { char pad00[0xc]; u32 player; char pad10[8]; u32 kind_hash; char pad1c[0x14]; } Q5f2nRuSide;
typedef struct Q5f2nRuDef { char pad00[0xc]; int sides_rel; } Q5f2nRuDef;
typedef struct Q5f2nRuState { char pad00[0xd6]; u8 done; char padd7; int result; } Q5f2nRuState;
typedef struct Q5f2nRuSelf { char pad00[0x20]; Q5f2nRuState *state; Q5f2nRuDef *def; } Q5f2nRuSelf;
typedef struct Q5f2nRuRng { u32 pad_00; u32 xs; u32 lcg; } Q5f2nRuRng;
typedef struct Q5f2nRuEng { u8 pad[0x228]; Q5f2nRuRng rng; } Q5f2nRuEng;
extern Q5f2nRuTable *lbl_88D458F0;
extern Q5f2nRuEng *lbl_88D45B1C;
extern const Q5f2nRuRange lbl_88C6CFB8[7];
extern const Q5f2nRuRange lbl_88C6D00C[5];
extern const int lbl_88C6D048[];
extern Q5f2nRuRec *ts4_hash_find_arg_88180F08(Q5f2nRuTable *table, struct Ga3Id hash, Q5f2nRuKey *key, Q5f2nRuHandle handle);
extern u32 ts4_hash_to_kind_888C1AB8(u32 *p);

static __forceinline Q5f2nRuSide *q5f2n_ru_sides(Q5f2nRuDef *d)
{ int *rel = &d->sides_rel; return (Q5f2nRuSide *)((char *)rel + *rel); }
static __forceinline void q5f2n_ru_key(Q5f2nRuKey *key, u32 v) { key->kind = 0; key->value = v; key->count = 1; }
static __forceinline Q5f2nRuRec *q5f2n_ru_find(Q5f2nRuKey *key)
{
    Q5f2nRuHandle none;
    struct Ga3Id hash;
    none.node = 0;
    none.offset = 0xFFFFF;
    none.extra = 0;
    hash.value = 0x00DEEEF6u;
    return ts4_hash_find_arg_88180F08(lbl_88D458F0, hash, key, none);
}
static __forceinline u32 q5f2n_ru_below(u32 n)
{
    Q5f2nRuRng *r = &lbl_88D45B1C->rng;
    u32 x, l;
    x = r->xs;
    x ^= x >> 15;
    l = r->lcg * 0x10DCD;
    r->lcg = l;
    x ^= x << 17;
    r->xs = x;
    return (u32)((u64)(l ^ x) % (u64)n);
}

void ts4_pub_roll_upset_888E3D78(Q5f2nRuSelf *self)
{
    Q5f2nRuKey ka, kb;
    Q5f2nRuRec *ra, *rb;
    int dk, dl;
    u32 i;
    self->state->done = 0;
    q5f2n_ru_key(&ka, q5f2n_ru_sides(self->def)[0].player);
    q5f2n_ru_key(&kb, q5f2n_ru_sides(self->def)[1].player);
    ra = q5f2n_ru_find(&ka);
    rb = q5f2n_ru_find(&kb);
    { u32 k1 = ts4_hash_to_kind_888C1AB8(&q5f2n_ru_sides(self->def)[1].kind_hash);
    u32 k0 = ts4_hash_to_kind_888C1AB8(&q5f2n_ru_sides(self->def)[0].kind_hash);
    dk = k0 - k1; }
    dl = ra->level - rb->level;
    for (i = 0; i < 7; i++) {
        if (dk >= lbl_88C6CFB8[i].lo && dk <= lbl_88C6CFB8[i].hi) { dk = lbl_88C6CFB8[i].row; break; }
    }
    for (i = 0; i < 5; i++) {
        if (dl >= lbl_88C6D00C[i].lo && dl <= lbl_88C6D00C[i].hi) { dl = lbl_88C6D00C[i].row; break; }
    }
    {
        int threshold = lbl_88C6D048[dk * 5 + dl];
        int roll = (int)(q5f2n_ru_below(100) + 1);
        if (roll <= threshold)
            self->state->result = 0;
        else
            self->state->result = 1;
    }
    self->state->done = 1;
}
