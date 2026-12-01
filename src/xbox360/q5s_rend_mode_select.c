/* Renderer: copy a mode-table entry into its user and note a kind-class change. LTCG route, /Oc. */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Ts4RendModeEntry {
    char pad_0000[0x18];
    int kind;               /* +0x18 V 886EE7A0: compared with 2 (signed) */
    char pad_001c[4];
    int f_20;               /* +0x20 V 886EE7A0 */
    int f_24;               /* +0x24 V 886EE7A0 */
    char pad_0028[5];
    u8 f_2d;                /* +0x2D V 886EE7A0 */
    char pad_002e[2];
    int f_30;               /* +0x30 V 886EE7A0 */
    char pad_0034[0xC];
} Ts4RendModeEntry;         /* 0x40 V 886EE7A0 (index scale) */

typedef struct Ts4RendModeTable {
    char pad_0000[0x40];
    Ts4RendModeEntry *entries;  /* +0x40 V 886EE7A0 */
    char pad_0044[0x30];
    int locked;                 /* +0x74 V 886EE7A0: non-zero = selection ignored */
} Ts4RendModeTable;

typedef struct Ts4RendModeUser {
    char pad_0000[0x68];
    int f_68;               /* +0x68 V 886EE7A0: entry +0x30 */
    char pad_006c[4];
    int f_70;               /* +0x70 V 886EE7A0: entry +0x24 */
    u32 kind;               /* +0x74 V 886EE7A0: entry kind (compared unsigned here) */
    char pad_0078[4];
    u8 f_7c;                /* +0x7C V 886EE7A0: entry +0x2D */
    char pad_007d[0x31C - 0x7D];
    int f_31c;              /* +0x31C V 886EE7A0: entry +0x20 */
    char pad_0320[4];
    u8 kind_class_changed;  /* +0x324 V 886EE7A0 */
    char pad_0325[3];
    Ts4RendModeTable *table;    /* +0x328 V 886EE7A0 */
} Ts4RendModeUser;

/* 0x886EE7A0: unless the table is locked, take entry `index`: copy four of its fields and the kind, and
 * record whether the kind moved across the "kind > 2" boundary. */
void ts4_rend_mode_select_886EE7A0(Ts4RendModeUser *o, int index)
{
    Ts4RendModeTable *t = o->table;
    Ts4RendModeEntry *m;
    u8 was;
    if (t->locked != 0) return;
    m = &t->entries[index];
    was = o->kind > 2;
    o->f_7c = m->f_2d;
    o->f_31c = m->f_20;
    o->f_68 = m->f_30;
    o->f_70 = m->f_24;
    o->kind_class_changed = was != (m->kind > 2);
    o->kind = m->kind;
}
