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
    unsigned int extra;     /* +0x08 U */
} Ts4RendHandle;

/*
 * g_Display, the Pam Display renderer singleton at lbl_88D45AD4 (renderer-map.md 1.1 [code]).
 * Only the fields proven by matched functions are named.
 */
typedef struct Ts4RendDisplay {
    char pad_0000[0x164];
    void *queue_164;                /* +0x164 V 88770830: render command queue (active) */
    void *queue_168;                /* +0x168 V 88770830: used when queue_164 == queue_16C */
    void *queue_16C;                /* +0x16C V 88770830 */
    char pad_0170[0x1D64 - 0x170];
    unsigned int *packets_begin;    /* +0x1D64 V 88703DC8 8875F308: sorted render-packet pointer array */
    unsigned int *packets_end;      /* +0x1D68 V 88703DC8 8875F308 */
    char pad_1D6C[0x1562C - 0x1D6C];
    int packet_count;               /* +0x1562C V 88703DC8: packets_end - packets_begin at sort time */
    int xdata_total_15630;          /* +0x15630 V 88700000: running sum of an xdata int child (0x9BD0BE71) */
} Ts4RendDisplay;

#endif /* TS4_RENDER_H */
