#include "host_compat.h"
/* Swing animation engine: flag-matrix row resolver. */
#include "include/ts4/ts4.h"

#ifndef _MSC_VER
#define __forceinline inline
#endif

/* 0x886CE700: resolve the outputs of one row of the flag matrix. For every {bit column, out} binding of
 * the target the lowest set bit of the row word picks a value from that column's table (0 when none is
 * set); then the three mode masks at +0x98/+0x9C/+0xA0 are tested against the row's mode word. */
typedef struct Q5sR8Bind8 { unsigned int column; unsigned int *out; } Q5sR8Bind8;
typedef struct Q5sR8Column10 { Ts4RelArray values; char pad_08[8]; } Q5sR8Column10;
typedef struct Q5sR8FlagTable {
    char pad_00[8];
    Ts4RelArray columns;     /* +0x08 Q5sR8Column10[]; count = words per row */
    char pad_10[0x84 - 0x10];
    Ts4RelArray words;       /* +0x84 unsigned int[] */
} Q5sR8FlagTable;
typedef struct Q5sR8FlagOwner {
    char pad_00[0xC];
    Q5sR8FlagTable *table;   /* +0x0C */
    char pad_10[0x94 - 0x10];
    unsigned int mode_word;  /* +0x94 */
    unsigned int mask_a;     /* +0x98 */
    unsigned int mask_b;     /* +0x9C */
    unsigned int mask_c;     /* +0xA0 */
} Q5sR8FlagOwner;
typedef struct Q5sR8FlagTarget {
    char pad_000[0x280];
    Ts4RelArray binds;       /* +0x280 Q5sR8Bind8[] */
    char pad_288[0x440 - 0x288];
    unsigned char any;       /* +0x440 */
    unsigned char mode_a;    /* +0x441 */
    unsigned char mode_b;    /* +0x442 */
    unsigned char mode_c;    /* +0x443 */
} Q5sR8FlagTarget;

TS4_UNUSED_HELPER static __forceinline int q5s_r8_low_bit(unsigned int w)
{
    unsigned int k;
    for (k = 0; k < 32; k++) {
        if (w & 1)
            return (int)k;
        w >>= 1;
    }
    return -1;
}

static __forceinline unsigned int *q5s_r8_u32_at(Ts4RelArray *a, int i)
{
    return (unsigned int *)((char *)a + a->offset) + i;
}
static __forceinline Q5sR8Column10 *q5s_r8_col_at(Ts4RelArray *a, int i)
{
    return (Q5sR8Column10 *)((char *)a + a->offset) + i;
}

void ts4_flag_row_resolve_886CE700(Q5sR8FlagOwner *self, int row, Q5sR8FlagTarget *t)
{
    Q5sR8FlagTable *tab = self->table;
    unsigned int *words = q5s_r8_u32_at(&tab->words, tab->columns.count * row);
    Ts4RelArray *binds = &t->binds;
    unsigned int i;
    unsigned int n = binds->count;
    unsigned int mode;
    for (i = 0; i < n; i++) {
        Q5sR8Bind8 *b = TS4_REL_AT(Q5sR8Bind8, binds, i);
        unsigned int col = b->column;
        unsigned int w = words[col];
        int bit = -1;
        unsigned int k;
        unsigned int *out;
        for (k = 0; k < 32; k++) {
            if (w & 1) {
                bit = k;
                break;
            }
            w >>= 1;
        }
        out = b->out;
        if (bit >= 0) {
            Q5sR8Column10 *c = q5s_r8_col_at(&tab->columns, col);
            *out = *q5s_r8_u32_at(&c->values, bit);
        } else {
            *out = 0;
        }
    }
    mode = words[self->mode_word];
    t->any = 0;
    if (mode) {
        if ((self->mask_a & mode) == self->mask_a) {
            t->mode_b = 0; t->mode_c = 0; t->mode_a = 1; t->any = 1;
            return;
        }
        if ((self->mask_b & mode) == self->mask_b) {
            t->mode_a = 0; t->mode_b = 0; t->mode_c = 1; t->any = 1;
            return;
        }
        if ((self->mask_c & mode) == self->mask_c) {
            t->mode_a = 0; t->mode_c = 0; t->mode_b = 1; t->any = 1;
        }
    }
}
