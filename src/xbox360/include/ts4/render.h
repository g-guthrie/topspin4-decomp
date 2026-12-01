/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex) shared renderer types: render.h
 * Pam Display renderer, 0x886E8000-0x88780000. Conventions and evidence tags: docs/agents/types.md.
 * Names follow docs/renderer-map.md where it has one. Not part of ts4.h: renderer sources include it as
 *     #include "include/ts4/render.h"
 */
#ifndef TS4_RENDER_H
#define TS4_RENDER_H

#include "base.h"

/*
 * 12-byte data handle {node, offset, extra}. Evidence: V 886F79F8 (element of the handle vector),
 * V 886EF330 / 886EF3B8 (returned through a hidden pointer by vtable slot 7 of a handle source; node read
 * signed, offset compared with 0xFFFFF). The default value is {0, 0xFFFFF, 0} (U 886F5838, 88771258).
 */
#define TS4_REND_HANDLE_NO_OFFSET 0xFFFFFu
typedef struct Ts4RendHandle {
    int node;               /* +0x00 V 886EF330: 0 = no node */
    unsigned int offset;    /* +0x04 V 886EF330: 0xFFFFF = none */
    unsigned int extra;     /* +0x08 V 88708C00: pool the handle resolves in (first argument of 0x88923530) */
} Ts4RendHandle;

/*
 * Display layer record, 0xB0 bytes, array at g_Display+0x1D54. Evidence: V 886F3C28 (frames, current),
 * U near-miss 88701E80 (+0x8E, +0xA4).
 */
typedef struct Ts4RendLayer {
    char pad_0000[0x18];
    unsigned short *frames_begin;   /* +0x18 V 886F3C28 */
    unsigned short *frames_end;     /* +0x1C V 886F3C28 */
    char pad_0020[0x8E - 0x20];
    short value_8e;                 /* +0x8E U near-miss 88701E80: set for every layer of an xdata object */
    unsigned short current;         /* +0x90 V 886F3C28: selected frame */
    char pad_0092[0xA4 - 0x92];
    signed char state_a4;           /* +0xA4 U near-miss 88701E80: set to -1 together with value_8e */
    char pad_00a5[0xB0 - 0xA5];
} Ts4RendLayer;

/* Node of a per-object layer chain (g_Display+0x60 table). Evidence: U near-miss 88701E80. */
typedef struct Ts4RendLayerLink {
    struct Ts4RendLayerLink *next;  /* +0x00 U near-miss 88701E80 */
    int layer;                      /* +0x04 U near-miss 88701E80: index into the layer array */
} Ts4RendLayerLink;

/* Table at g_Display+0x60: chain heads indexed by an object's slot (+0x18 of the resolved object). */
typedef struct Ts4RendLayerTable {
    Ts4RendLayerLink **heads;       /* +0x00 U near-miss 88701E80 */
} Ts4RendLayerTable;

/* Entry of the name map at g_Display+0xA0: CRC-32 of a name and the index it maps to. Evidence: V 886FEB18. */
typedef struct Ts4RendNameEntry {
    unsigned int key;               /* +0x00 V 886FEB18: ts4_crc32_cstr_seed(0, name) */
    int value;                      /* +0x04 V 886FEB18 */
} Ts4RendNameEntry;

/* Unsorted name map (linear search). Evidence: V 886FEB18. */
typedef struct Ts4RendNameMap {
    Ts4RendNameEntry *begin;        /* +0x00 V 886FEB18 */
    Ts4RendNameEntry *end;          /* +0x04 V 886FEB18 */
} Ts4RendNameMap;

/* Record of the name table's array (0xB0 bytes). Evidence: V 886F8F18. */
typedef struct Ts4RendNamedRecord {
    char pad_0000[0x98];
    int value_98;                   /* +0x98 V 886F8F18: copied into a resolved-id triple */
    char pad_009C[0xB0 - 0x9C];
} Ts4RendNamedRecord;

/* The object g_Display+0xA0 points at: the name map followed by the records its values index.
 * (Ts4RendDisplay.name_map keeps its Ts4RendNameMap * type; cast to this view for `records`.) */
typedef struct Ts4RendNameRecordTable {
    Ts4RendNameMap map;             /* +0x00 V 886FEB18 886F8F18 */
    char pad_0008[0x18];
    Ts4RendNamedRecord *records;    /* +0x20 V 886F8F18 */
} Ts4RendNameRecordTable;

/* Key -> index tables reached from g_Display+0x1C and +0x2C (same 8-byte entries as the name map).
 * Evidence: V 886F8F18. */
typedef struct Ts4RendKeyTable1C {
    char pad_0000[0xC];
    Ts4RendNameMap map;             /* +0x0C V 886F8F18 (begin/end only) */
} Ts4RendKeyTable1C;
typedef struct Ts4RendKeyTable2C {
    char pad_0000[4];
    Ts4RendNameMap map;             /* +0x04 V 886F8F18 (begin/end only) */
} Ts4RendKeyTable2C;

/* Four floats (one shader constant register). */
typedef struct Ts4RendVec4f {
    float x, y, z, w;
} Ts4RendVec4f;

/* 0x80-byte block of the display's constant bank (g_Display+0x15650). Evidence: V 887074E0. */
typedef struct Ts4RendConstBlock {
    char pad_0000[0x40];
    Ts4RendVec4f row[4];            /* +0x40 V 887074E0: rows 0-2 go to pixel shader c29-c31 */
} Ts4RendConstBlock;

/*
 * The D3D device as the game's inlined SetPixelShaderConstantF sees it. Evidence: V 887074E0 (registers
 * 29-31 at +0x1950.., pending mask at +8); the vertex shader bank at +0x780 and its mask at +0 are
 * U near-miss 886F7110.
 */
#ifdef _MSC_VER
typedef unsigned __int64 Ts4RendU64;
#else
typedef unsigned long long Ts4RendU64;
#endif
typedef struct Ts4RendDevice {
    Ts4RendU64 pending_vs;          /* +0x00 U near-miss 886F7110 */
    Ts4RendU64 pending_ps;          /* +0x08 V 887074E0: bit 63 - reg/4 set when a register group is written */
    char pad_0010[0x1780 - 0x10];
    Ts4RendVec4f ps_const[0x100];   /* +0x1780 V 887074E0 */
} Ts4RendDevice;

/*
 * g_Display, the Pam Display renderer singleton at lbl_88D45AD4 (renderer-map.md 1.1 [code]).
 * Only the fields proven by matched functions are named.
 */
/* D3DVIEWPORT9 as the renderer keeps it (0x18 bytes). V 8874B668 (all six fields), 887534F0. */
typedef struct Ts4RendViewport {
    unsigned int x;         /* +0x00 */
    unsigned int y;         /* +0x04 */
    unsigned int width;     /* +0x08 */
    unsigned int height;    /* +0x0C */
    float min_z;            /* +0x10 */
    float max_z;            /* +0x14 */
} Ts4RendViewport;

/* RGBA float colour (D3DCOLORVALUE layout). V 887533F8. */
typedef struct Ts4RendColorF {
    float r, g, b, a;
} Ts4RendColorF;

/* Render-texture table entry, 0x44 bytes (renderer-map.md "Render-texture table"). */
typedef struct Ts4RendTextureEntry {
    char pad_0000[8];
    void *texture;          /* +0x08 V 887534F0: D3D texture (GetLevelDesc source) */
    char pad_000C[0xC];
    Ts4RendColorF clear;    /* +0x18 V 887533F8: clear colour */
    char pad_0028[0x1C];
} Ts4RendTextureEntry;

/* Render-texture table at *(g_Display + 0x10). */
typedef struct Ts4RendTextureTable {
    char pad_0000[0x4];
    Ts4RendNameMap names;           /* +0x04 V 8863AE08: name CRC -> render-texture index */
    char pad_000C[0x24 - 0xC];
    Ts4RendTextureEntry *entries;   /* +0x24 V 887533F8 887534F0 */
} Ts4RendTextureTable;

/* Render target object used by ClearTarget (0x887533F8) and the pass viewport setters. */
typedef struct Ts4RendTarget {
    char pad_0000[0x8C];
    int texture_index;              /* +0x8C V 887533F8: index into Ts4RendTextureTable.entries */
    char pad_0090[4];
    Ts4RendViewport viewport;       /* +0x94 V 887533F8 8874B668: current viewport */
    Ts4RendViewport full_viewport;  /* +0xAC V 8874B730: restored when the pass has no sub-rectangle */
    unsigned char reversed_z;       /* +0xC4 V 887533F8: Z clears to 0.0 instead of 1.0 */
} Ts4RendTarget;

/* Render pass view: its target and its own viewport. */
typedef struct Ts4RendPassView {
    char pad_0000[0x10];
    Ts4RendTarget *target;          /* +0x10 V 8874B668 8874B730: tested as a signed word (cmpwi) */
    char pad_0014[4];
    Ts4RendViewport viewport;       /* +0x18 V 8874B668 */
    int viewport_set;               /* +0x30 V 8874B730: set to 1 */
} Ts4RendPassView;

TS4_ASSERT_SIZE(Ts4RendViewport, 0x18);
TS4_ASSERT_SIZE(Ts4RendTextureEntry, 0x44);
TS4_ASSERT_OFFSET(Ts4RendTextureEntry, clear, 0x18);
TS4_ASSERT_OFFSET(Ts4RendTextureTable, entries, 0x24);
TS4_ASSERT_OFFSET(Ts4RendTarget, texture_index, 0x8C);
TS4_ASSERT_OFFSET(Ts4RendTarget, viewport, 0x94);
TS4_ASSERT_OFFSET(Ts4RendTarget, full_viewport, 0xAC);
TS4_ASSERT_OFFSET(Ts4RendTarget, reversed_z, 0xC4);
TS4_ASSERT_OFFSET(Ts4RendPassView, target, 0x10);
TS4_ASSERT_OFFSET(Ts4RendPassView, viewport, 0x18);
TS4_ASSERT_OFFSET(Ts4RendPassView, viewport_set, 0x30);

typedef struct Ts4RendDisplay {
    char pad_0000[0x10];
    Ts4RendTextureTable *textures;  /* +0x10 V 887533F8 887534F0: render-texture table */
    char pad_0014[0x1C - 0x14];
    Ts4RendKeyTable1C *keys_1c;     /* +0x1C V 886F8F18 */
    char pad_0020[0x2C - 0x20];
    Ts4RendKeyTable2C *keys_2c;     /* +0x2C V 886F8F18 */
    char pad_0030[0x60 - 0x30];
    Ts4RendLayerTable *layer_table; /* +0x60 U near-miss 88701E80 */
    char pad_0064[0xA0 - 0x64];
    Ts4RendNameMap *name_map;       /* +0xA0 V 886FEB18: name CRC -> index */
    char pad_00A4[0x164 - 0xA4];
    void *queue_164;                /* +0x164 V 88770830: render command queue (active) */
    void *queue_168;                /* +0x168 V 88770830: used when queue_164 == queue_16C */
    void *queue_16C;                /* +0x16C V 88770830 */
    char pad_0170[0x1D54 - 0x170];
    Ts4RendLayer *layers;           /* +0x1D54 V 886F3C28 */
    char pad_1D58[0x1D64 - 0x1D58];
    unsigned int *packets_begin;    /* +0x1D64 V 88703DC8 8875F308: sorted render-packet pointer array */
    unsigned int *packets_end;      /* +0x1D68 V 88703DC8 8875F308 */
    char pad_1D6C[0x1562C - 0x1D6C];
    int packet_count;               /* +0x1562C V 88703DC8: packets_end - packets_begin at sort time */
    int xdata_total_15630;          /* +0x15630 V 88700000: running sum of an xdata int child (0x9BD0BE71) */
    char pad_15634[0x15650 - 0x15634];
    Ts4RendConstBlock *const_blocks; /* +0x15650 V 887074E0: per-packet constant bank, 0x80 bytes per block */
    char pad_15654[0x15680 - 0x15654];
    int heap_flags;                 /* +0x15680 V 8874E3F8 8874E518: flags argument of main-heap allocations (0x88613268) made for the display */
    char pad_15684[0x15720 - 0x15684];
    Ts4RendDevice *device;          /* +0x15720 V 887074E0: D3D device (renderer-map.md 1.1) */
} Ts4RendDisplay;
TS4_ASSERT_OFFSET(Ts4RendDisplay, heap_flags, 0x15680);

#endif /* TS4_RENDER_H */
