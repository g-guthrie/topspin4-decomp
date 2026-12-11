/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): engine slot-flag scan (q5s pub).
 * Route: LTCG (/Oc). Context: src/xbox360/fk6_000.c, src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_pub_slot_scan.json.
 * The engine flag is written from a volatile stack byte (target: stb 1 to 0x50(r1), lbz, stb to +0x274).
 */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5sPubXNode Q5sPubXNode;
typedef struct Q5sPubXRef { Q5sPubXNode *node; u32 offset; u32 extra; } Q5sPubXRef;
typedef struct Q5sPubXNodeVt { void *s[10]; u32 *(*get)(Q5sPubXNode *n, Q5sPubXRef *r, u32 offset, u32 size); } Q5sPubXNodeVt;
struct Q5sPubXNode { Q5sPubXNodeVt *vt; };

typedef struct Q5sPubSlot { u8 pad00[0x30]; u16 flags30; u16 pad32; u16 flags34; u8 pad36[0xc4 - 0x36]; } Q5sPubSlot;
typedef struct Q5sPubSlotTable {
    u8 pad00[0x1c];
    int default_index;   /* +0x1c */
    u8 pad20[0x30 - 0x20];
    int *map;            /* +0x30 */
    int map_count;       /* +0x34 */
    u8 pad38[4];
    Q5sPubSlot *slots;   /* +0x3c */
    u32 count;           /* +0x40 */
} Q5sPubSlotTable;
typedef struct Q5sPubEngine { u8 pad000[0x234]; Q5sPubSlotTable *slots; u8 pad238[0x274 - 0x238]; u8 f274; } Q5sPubEngine;

extern Q5sPubEngine *lbl_88D45B1C;
extern const char lbl_880D41AC[];
extern void ts4_if_set_u32_off0_8862BE08(Q5sPubXRef *out, const char *path);

static int q5s_pub_slot_index(Q5sPubSlotTable *t, int i)
{
    int k;
    if (i < t->map_count) {
        k = t->map[i];
        if (k != -1)
            return k;
    }
    return t->default_index;
}

/* Swing_DLL.xex 0x888E7F68: if any slot has bit 0x40 set in either flag word, set the engine flag at +0x274
 * and write hash 0xF7683059 to the xdata value at lbl_880D41AC. */
void ts4_pub_scan_slot_flags_888E7F68(void)
{
    Q5sPubEngine *eng = lbl_88D45B1C;
    Q5sPubSlotTable *t = eng->slots;
    u32 n = t->count;
    int i;
    for (i = 0; (u32)i < n; i++) {
        Q5sPubSlot *s = &t->slots[q5s_pub_slot_index(t, i)];
        if (s) {
            if ((s->flags34 & 0x40) == 0x40 || (s->flags30 & 0x40) == 0x40) {
                volatile u8 f = 1;
                Q5sPubXRef r;
                eng->f274 = f;
                ts4_if_set_u32_off0_8862BE08(&r, lbl_880D41AC);
                *r.node->vt->get(r.node, &r, r.offset, 4) = 0xF7683059u;
                return;
            }
        }
    }
}
