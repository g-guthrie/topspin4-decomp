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
typedef struct Ts4RendDisplay {
    char pad_0000[0x60];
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
    char pad_15654[0x15720 - 0x15654];
    Ts4RendDevice *device;          /* +0x15720 V 887074E0: D3D device (renderer-map.md 1.1) */
} Ts4RendDisplay;

#endif /* TS4_RENDER_H */
