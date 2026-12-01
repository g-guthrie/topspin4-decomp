/* q5s math: two sister "sync tint" updates. Each copies the global current color (root->src+0x190) into the
 * object's color (dirty flag set on any lane change), then in mode 1 copies the five published tuning floats
 * (lbl_88D45A34, lbl_88C69CB4..CC0, see me_ts4_publish_tuning_floats_881CC958.c) into the first five floats of the
 * object's self-relative parameter array. Lane 4 is compared against the 4th tuning float (CBC) but set from the
 * 5th (CC0), as in the target. */
#include "include/ts4/ts4.h"

typedef struct Ts4TintColor { float x, y, z, w; } Ts4TintColor;
typedef struct Ts4TintSource { char pad0[0x190]; Ts4TintColor color; /* +0x190 */ } Ts4TintSource;
typedef struct Ts4TintRoot { int pad0; Ts4TintSource *src; /* +0x04 */ } Ts4TintRoot;
extern Ts4TintRoot *lbl_88D41FC4;
extern float lbl_88D45A34, lbl_88C69CB4, lbl_88C69CB8, lbl_88C69CBC, lbl_88C69CC0;

typedef struct Ts4TintObjA {
    char pad0[0xa8];
    Ts4RelArray params;          /* +0xa8 V 8827AD68 */
    char padb0[0xe1 - 0xb0];
    unsigned char dirty;         /* +0xe1 V 8827AD68 */
    char pade2[2];
    Ts4TintColor color;          /* +0xe4 V 8827AD68 */
    char padf4[0xf9 - 0xf4];
    unsigned char mode;          /* +0xf9 V 8827AD68 */
} Ts4TintObjA;

typedef struct Ts4TintObjB {
    char pad0[0x12c];
    Ts4RelArray params;          /* +0x12c V 8827B5E0 */
    char pad134[0x15d - 0x134];
    unsigned char dirty;         /* +0x15d V 8827B5E0 */
    char pad15e[1];
    unsigned char mode;          /* +0x15f V 8827B5E0 */
    Ts4TintColor color;          /* +0x160 V 8827B5E0 */
} Ts4TintObjB;

/* The six dead pads set the operand-order symbol numbering (matching-tips "Self-relative add order"):
 * they give the target's `add r11,r11(base),r10(offset)`. */
void ts4_tint_sync_8827AD68(Ts4TintObjA *o)
{
    int pad0 = 0, pad1 = 0, pad2 = 0, pad3 = 0, pad4 = 0, pad5 = 0;
    Ts4TintColor v = lbl_88D41FC4->src->color;
    (void)pad0; (void)pad1; (void)pad2; (void)pad3; (void)pad4; (void)pad5;
    o->dirty = 0;
    if (o->color.x != v.x || o->color.y != v.y || o->color.z != v.z || o->color.w != v.w) {
        o->color.x = v.x;
        o->dirty = 1;
        o->color.y = v.y;
        o->color.z = v.z;
        o->color.w = v.w;
    }
    if (o->mode == 1) {
        Ts4RelArray *h = &o->params;
        float *p = TS4_REL_AT(float, h, 0);
        if (p[0] != lbl_88D45A34 || p[1] != lbl_88C69CB4 || p[2] != lbl_88C69CB8 || p[3] != lbl_88C69CBC ||
            p[4] != lbl_88C69CBC) {
            p[0] = lbl_88D45A34;
            p[1] = lbl_88C69CB4;
            p[2] = lbl_88C69CB8;
            p[3] = lbl_88C69CBC;
            p[4] = lbl_88C69CC0;
            o->dirty = 1;
        }
    }
}

void ts4_tint_sync_8827B5E0(Ts4TintObjB *o)
{
    int pad0 = 0, pad1 = 0, pad2 = 0, pad3 = 0, pad4 = 0, pad5 = 0;
    Ts4TintColor v = lbl_88D41FC4->src->color;
    (void)pad0; (void)pad1; (void)pad2; (void)pad3; (void)pad4; (void)pad5;
    o->dirty = 0;
    if (o->color.x != v.x || o->color.y != v.y || o->color.z != v.z || o->color.w != v.w) {
        o->color.x = v.x;
        o->dirty = 1;
        o->color.y = v.y;
        o->color.z = v.z;
        o->color.w = v.w;
    }
    if (o->mode == 1) {
        Ts4RelArray *h = &o->params;
        float *p = TS4_REL_AT(float, h, 0);
        if (p[0] != lbl_88D45A34 || p[1] != lbl_88C69CB4 || p[2] != lbl_88C69CB8 || p[3] != lbl_88C69CBC ||
            p[4] != lbl_88C69CBC) {
            p[0] = lbl_88D45A34;
            p[1] = lbl_88C69CB4;
            p[2] = lbl_88C69CB8;
            p[3] = lbl_88C69CBC;
            p[4] = lbl_88C69CC0;
            o->dirty = 1;
        }
    }
}
