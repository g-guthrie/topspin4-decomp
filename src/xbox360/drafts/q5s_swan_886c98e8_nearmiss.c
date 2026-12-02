/* nmo4 2026-12-02: still 2 off (plain /Oc /DV=1). Lever N on state (pointer-to-field store first, after bit, via a hoisted int *ps) and lever D (memcpy of a zero into state, first or last): 2 (4 when the state store follows a and b). */
/* nearmiss: 2 off with /Oc /DV=1 /DW=0 (plain or LTCG); blocker: scheduler puts `li bit,1` before `stw state` at the inner-loop pre-header for every statement order / loop form tried (target: stw; li; mr; mr); perm_auto 314 candidates no gain */
/* 0x886C98E8: for each (index) pair in a list, run the matching probe over
 * the indexed group's ids and over the global default id, collecting two
 * bitmasks (bit 31 = default id). */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Q5sSwanMask_Ctx Q5sSwanMask_Ctx;
typedef void (*Q5sSwanMask_Probe)(Q5sSwanMask_Ctx *ctx, u32 id, u8 *a, u8 *b, int *state);

struct Q5sSwanMask_Ctx {
    void *unk0;
    Q5sSwanMask_Probe *probes;
};

typedef struct Q5sSwanMask_Pair {
    int index;
    int unk4;
} Q5sSwanMask_Pair;

typedef struct Q5sSwanMask_List {
    Q5sSwanMask_Pair *data;
    int count;
} Q5sSwanMask_List;

typedef struct Q5sSwanMask_Group {
    int off;
    int count;
    int unk8;
    int unkC;
} Q5sSwanMask_Group;

typedef struct Q5sSwanMask_Table {
    int off;
} Q5sSwanMask_Table;

typedef struct Q5sSwanMask_Owner {
    int unk0;
    int unk4;
    Q5sSwanMask_Table table;
} Q5sSwanMask_Owner;

typedef struct Q5sSwanMask_Globals {
    char pad0[0x27C];
    u32 default_id;
} Q5sSwanMask_Globals;

extern Q5sSwanMask_Globals *lbl_88D45B1C;

void ts4_swan_collect_probe_masks_886C98E8(Q5sSwanMask_List *list, Q5sSwanMask_Owner *owner,
                                           Q5sSwanMask_Ctx *ctx, u32 *out_a, u32 *out_b)
{
    Q5sSwanMask_Probe *probe = ctx->probes;
    Q5sSwanMask_Pair *first = list->data;
    Q5sSwanMask_Pair *end = first + list->count;
    Q5sSwanMask_Pair *it = first;
    Q5sSwanMask_Table *table = &owner->table;

    int i = 0;

    for (; it != end; ++it) {
        Q5sSwanMask_Group *g = (Q5sSwanMask_Group *)((char *)table + table->off) + it->index;
        int off = g->off;
        u32 *p = 0;
        u32 *pe;
        int state;
        u32 bit;
        u32 a, b;
        u8 fa, fb;

        if (off != -1)
            p = (u32 *)((char *)g + off);
#if Y == 1
        pe = off != -1 ? (u32 *)((char *)g + off) + g->count : 0;
#elif Y == 2
        if (off != -1)
            pe = (u32 *)((char *)g + off) + g->count;
        else
            pe = 0;
#elif Y == 3
        { u32 *t = 0; if (off != -1) t = (u32 *)((char *)g + off) + g->count; pe = t; }
#else
        pe = 0;
        if (off != -1)
            pe = (u32 *)((char *)g + off) + g->count;
#endif
#if W == 9
        for (state = 0, bit = 1, a = 0, b = 0; p != pe; ++p) {
#else
#if W == 1
        bit = 1;
        state = 0;
        a = 0;
        b = 0;
#elif W == 2
        state = 0;
        a = 0;
        b = 0;
        bit = 1;
#elif W == 3
        a = 0;
        b = 0;
        state = 0;
        bit = 1;
#elif W == 4
        state = 0;
        a = 0;
        bit = 1;
        b = 0;
#elif W == 5
        a = 0;
        b = 0;
        bit = 1;
        state = 0;
#elif W == 0
        state = 0;
        bit = 1;
        a = 0;
        b = 0;
#elif W == 10
        a = b = state = 0;
        bit = 1;
#elif W == 11
        state = 0;
        a = state;
        b = state;
        bit = 1;
#elif W == 12
        bit = 1;
        b = a = state = 0;
#elif W == 13
        { int z = 0; state = z; bit = 1; a = z; b = z; }
#elif W == 14
        bit = 1;
        a = 0;
        b = 0;
        *(volatile int *)&state = 0;
#elif W == 8
        bit = 1;
        a = 0;
        b = 0;
#endif
#if X == 1
        if (p != pe) do {
#elif X == 2
        while (p != pe) {
#else
        for (; p != pe; ++p) {
#endif
#endif
            fa = 0;
            fb = 0;
            (*probe)(ctx, *p, &fa, &fb, &state);
            a |= fa ? bit : 0;
            b |= fb ? bit : 0;
            bit <<= 1;
#if X == 1
            ++p;
        } while (p != pe);
#elif X == 2
            ++p;
        }
#else
        }
#endif
#if V == 1
        fa = 0;
        fb = 0;
#else
        fb = 0;
        fa = 0;
#endif
        (*probe)(ctx, lbl_88D45B1C->default_id, &fa, &fb, &state);
        out_a[i] = a | (fa ? 0x80000000 : 0);
        out_b[i] = b | (fb ? 0x80000000 : 0);
        ++i;
        ++probe;
    }
}
