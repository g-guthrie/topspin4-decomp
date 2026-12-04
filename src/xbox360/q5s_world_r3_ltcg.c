/* World subsystem, round 3 (LTCG route, /Oc). Float constants are written as literals: under LTCG they land in the
 * shared pool at g_ts4_script_constants, which reproduces the target's base+offset loads and operand order. */
typedef unsigned char u8;

/* ---- 0x888C51D0 */
typedef struct Q5WRel { int off; } Q5WRel;
typedef struct Q5WBankRow { Q5WRel items; int pad[3]; } Q5WBankRow;      /* 0x10 bytes */
typedef struct Q5WBankTab { char pad0[0x50]; Q5WRel rows; } Q5WBankTab;
typedef struct Q5WBankSel {
    char pad0[0xec];
    float value;        /* +0xec */
    char padf0[0x190 - 0xf0];
    int row;            /* +0x190 */
    int col;            /* +0x194 */
} Q5WBankSel;
typedef struct Q5WBankCounter {
    char pad0[0x28];
    Q5WBankTab *tab;    /* +0x28 */
    char pad2c[8];
    Q5WBankSel *sel;    /* +0x34 */
    char pad38[0x98 - 0x38];
    u8 live[8];         /* +0x98 */
    int count[8];       /* +0xa0 */
} Q5WBankCounter;

static Q5WBankRow *q5w_row_at(Q5WRel *r, int i) { return (Q5WBankRow *)((char *)r + (i * 16 + r->off)); }
static int q5w_item_at(Q5WBankRow *r, int i) { return *(int *)((char *)r + (i * 4 + r->items.off)); }

/* Swing_DLL.xex 0x888C51D0: look up the bank index k of the selected (row, col) in the self-relative row table at
 * tab(+0x28)+0x50, count it in count[k], and clear live[k] when the selection value (+0xec) is outside [-0.3, 0.2]. */
void ts4_bank_count_selected_888C51D0(Q5WBankCounter *o)
{
    float v;
    int k = q5w_item_at(q5w_row_at(&o->tab->rows, o->sel->row), o->sel->col);
    o->count[k]++;
    v = o->sel->value;
    if (v < -0.3f || v > 0.2f)
        o->live[k] = 0;
}

/* ---- 0x888C1910 */
typedef struct Q5WScaleDst { char pad0[0x6c]; int value; } Q5WScaleDst;
typedef struct Q5WScaleLink { char pad0[0x10]; Q5WScaleDst *dst; } Q5WScaleLink;
typedef struct Q5WScaleDims { char pad0[0x30]; int w; int h; } Q5WScaleDims;
typedef struct Q5WScaleView {
    char pad0[0x44];
    Q5WScaleLink *link;     /* +0x44 */
    char pad48[4];
    Q5WScaleDims *dims;     /* +0x4c */
} Q5WScaleView;
typedef struct Q5WScaler {
    char pad0[4];
    Q5WScaleView *view;     /* +0x04 */
    char pad8[0x54 - 8];
    u8 on;                  /* +0x54 */
    char pad55[3];
    int off;                /* +0x58 */
} Q5WScaler;

/* Swing_DLL.xex 0x888C1910: when enabled, dst->value = -off - (int)(h * -1000 / w). */
void ts4_set_scaled_offset_888C1910(Q5WScaler *a)
{
    if (!a->on)
        return;
    a->view->link->dst->value = -a->off - (int)((float)a->view->dims->h * -1000.0f / (float)a->view->dims->w);
}
