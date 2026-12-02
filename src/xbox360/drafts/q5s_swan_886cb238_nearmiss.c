/* nmo 2026-12-02: also tried statement if/else in both orders (0x164), a float local with a conditional overwrite (0x168), `set != 0 ?`, `set == 0 ?`, `set > 0`, `set & 0xff`, a select on the mask compare itself, q5s_r8_sel/q5s_r8_one helpers, a u8 or int local s carried to both stores, literal 0.0f (4-5 off), extern g_ts4_script_constants[0]/g_ts4_event_value operands (13 off / 0x168), and a 9x9 pad grid (after `int bit;` and `unsigned int mask;`) on the 2-off `set ? 1.0f : zero` form: 71 at 2 off, none better. */
/* nearmiss: 1 off; select arm order: target beq->fmr f0,f12(zero)/fallthrough f13(1.0f); "set ? 1.0f : zero" gives right branch but swapped f12/f13 (2 off), "!set ? zero : 1.0f" gives right regs but bne (1 off). Tried if/else, locals, extern g_ts4_event_value, literal 0.0f, perm_auto (best 2). check: python3 tools/fn_check_ltcg.py <abs src> ts4_flag_row_to_items_886CB238=0x886CB238 --flags /Oc --include ts4_anim_layer_index_886C66C0 --context src/xbox360/w8c_a.c --context flags(/Ob1):src/xbox360/gp7_anim_busy.cpp --context src/xbox360/pp1_pool_primer.c */
/* Swing animation engine: copy one row of the flag matrix into a keyed bit list. */
#include "include/ts4/ts4.h"

#ifndef _MSC_VER
#define __forceinline inline
#endif

static const float q5s_r8_zero = 0.0f;     /* pooled at 0x8814B440 (g_ts4_event_value) */
static __inline float q5s_r8_sel(unsigned char b) { return b ? 1.0f : q5s_r8_zero; }
static __inline float q5s_r8_one(void) { return 1.0f; }
static __inline float q5s_r8_pick(unsigned char c, float a, float b) { return c ? a : b; }

/* Flag matrix (same layout as in q5s_swan_r8_collect.c, 0x886CE700): columns at +0x08 (count = words
 * per row), nullable self-relative pointer to the 0x8C-byte clip records at +0x50, words at +0x84. */
typedef struct Q5sR8BitTable {
    char pad_00[8];
    Ts4RelArray columns;     /* +0x08 */
    char pad_10[0x50 - 0x10];
    int clips;               /* +0x50 self-relative, -1 = none; 0x8C-byte records */
    char pad_54[0x84 - 0x54];
    Ts4RelArray words;       /* +0x84 unsigned int[] */
} Q5sR8BitTable;
typedef struct Q5sR8BitOwner { char pad_00[0xC]; Q5sR8BitTable *table; /* +0x0C */ } Q5sR8BitOwner;
typedef struct Q5sR8BitItem {
    unsigned int key;        /* +0x00 */
    char pad_04[4];
    float value;             /* +0x08 1.0f when set */
    unsigned char set;       /* +0x0C */
    char pad_0d[3];
} Q5sR8BitItem;
typedef struct Q5sR8BitClipRef { char pad_00[8]; char *clip; /* +0x08 */ } Q5sR8BitClipRef;
typedef struct Q5sR8BitLayer { char pad_00[4]; Q5sR8BitClipRef *ref; /* +0x04 */ } Q5sR8BitLayer;
typedef struct Q5sR8BitSelf {
    char pad_00[0x24];
    Ts4RelArray *items;      /* +0x24 Q5sR8BitItem[], offset -1 = empty */
    Q5sR8BitOwner *owner;    /* +0x28 */
    char pad_2c[0x5C - 0x2C];
    Q5sR8BitLayer **begin;   /* +0x5C */
    Q5sR8BitLayer **end;     /* +0x60 */
} Q5sR8BitSelf;

int ts4_anim_layer_index_886C66C0(Q5sR8BitSelf *self);

static __forceinline unsigned int *q5s_r8_bits_row(Ts4RelArray *a, int i)
{
    return (unsigned int *)((char *)a + (i * 4 + a->offset));
}
static __forceinline char *q5s_r8_bits_clips(int *p)
{
    char *r = 0;
    int off = *p;
    if (off != -1)
        r = (char *)p + off;
    return r;
}
static __forceinline Q5sR8BitItem *q5s_r8_bits_begin(Ts4RelArray *a)
{
    Q5sR8BitItem *r = 0;
    if (a->offset != -1)
        r = (Q5sR8BitItem *)((char *)a + a->offset);
    return r;
}
static __forceinline Q5sR8BitItem *q5s_r8_bits_end(Ts4RelArray *a)
{
    Q5sR8BitItem *r = 0;
    if (a->offset != -1)
        r = (Q5sR8BitItem *)((char *)a + (a->count * 0x10 + a->offset));
    return r;
}

/* 0x886CB238: take the active layer's clip, find its row in the flag matrix and copy the row bits into
 * the item list: consecutive items with the same key read consecutive bits of one word, a new key moves
 * to the next word. */
void ts4_flag_row_to_items_886CB238(Q5sR8BitSelf *self)
{
    Q5sR8BitLayer **layers = self->begin;
    int idx;
    char *clip;
    Q5sR8BitTable *tab;
    unsigned int *words;
    Q5sR8BitItem *it;
    Q5sR8BitItem *end;
    unsigned int key;
    int bit;
    if (layers == self->end)
        return;
    idx = ts4_anim_layer_index_886C66C0(self);
    if (idx == -1)
        return;
    clip = layers[idx]->ref->clip;
    if (clip == 0)
        return;
    {
        int row = (int)(clip - q5s_r8_bits_clips(&((volatile Q5sR8BitOwner *)self->owner)->table->clips)) / 0x8C;
        tab = self->owner->table;
        words = q5s_r8_bits_row(&tab->words, row * tab->columns.count);
    }
    end = q5s_r8_bits_end(self->items);
    it = q5s_r8_bits_begin(self->items);
    key = it->key;
    bit = 0;
    for (; it != end; it++) {
        unsigned int mask;
        if (key != it->key) {
            words++;
            bit = 0;
            key = it->key;
        }
        mask = 1u << bit;
        it->set = (*words & mask) == mask;
        it->value = q5s_r8_pick(!it->set, q5s_r8_zero, 1.0f);
        bit++;
    }
}
