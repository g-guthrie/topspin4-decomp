/* FND: hand-grip layer update (0x886D6AD0).
 * Finds the active planner node, converts its clock to a clip phase, picks the
 * HandEvent take active at that phase (ts4_find_key_id_886C4760), lets
 * fn_886C6BA8 cross-fade the AnimIface+0x50C {RTTakeIndex, Weight} list towards
 * it, then pushes every listed hand take into the animset with its weight. */
/* LTCG: needs fn_886C48C8 in the link (stand-in src/xbox360/fnd_ctx_active_node_886C48C8.c, /Ob1) so t stays in f1. */

typedef struct FndClipDesc { unsigned char pad00[0x14]; float frames; } FndClipDesc;
typedef struct FndClipRef { unsigned char pad00[0x08]; FndClipDesc *desc; } FndClipRef;
typedef struct FndNode {
    unsigned char pad00[0x04];
    FndClipRef *clip;           /* +0x04 */
    unsigned char pad08[0x14 - 0x08];
    float phase_base;           /* +0x14 */
    unsigned char pad18[0x24 - 0x18];
    float start_time;           /* +0x24 */
} FndNode;
typedef struct FndHandEntry { int take; float weight; } FndHandEntry;
typedef struct FndHandList { int rel; int count; int cap; } FndHandList;
typedef struct FndAnimIface { unsigned char pad00[0x50C]; FndHandList hands; } FndAnimIface;
typedef struct FndEngine {
    unsigned char pad00[0x14];
    FndAnimIface *iface;        /* +0x14 */
    unsigned char pad18[0x20 - 0x18];
    void *animset;              /* +0x20 */
} FndEngine;
typedef struct FndLayers {
    unsigned char pad00[0x04];
    FndNode **nodes;            /* +0x04 */
    unsigned char pad08[0x18 - 0x08];
    FndEngine *engine;          /* +0x18 */
} FndLayers;

#ifdef _MSC_VER
extern float __fres(float);
#pragma intrinsic(__fres)
#else
#define __fres(x) (1.0f / (x))
#endif
extern float g_ts4_event_value;
extern int fn_886C48C8(FndLayers *self, float t);
extern int ts4_find_key_id_886C4760(FndLayers *self, FndClipDesc *desc, float phase);
extern void fn_886C6BA8(FndLayers *self, int take);
extern void ts4_push_tagged_element_88648020(void *sink, int id, float a, float *v, float b);

void ts4_hand_layer_update_886D6AD0(FndLayers *self, float *times)
{
    void *animset = self->engine->animset;
    int i = fn_886C48C8(self, times[0]);
    if (i != -1) {
        FndNode *n = self->nodes[i];
        FndClipDesc *desc = n->clip->desc;
        FndHandList *l;
        FndHandEntry *e, *end;
        float pair[2];
        float d = desc->frames - 1.0f;
        float inv = __fres(d);
        inv = ((1.0f - inv * d) + 1.0f) * inv;
        fn_886C6BA8(self, ts4_find_key_id_886C4760(self, desc, inv * (times[0] - n->start_time) + n->phase_base));
        l = &self->engine->iface->hands;
        end = 0;
        if (l->rel != -1)
            end = (FndHandEntry *)((char *)l + l->rel + l->count * 8);
        e = 0;
        if (l->rel != -1)
            e = (FndHandEntry *)((char *)l + l->rel);
        if (e != end) {
            float z;
            z = g_ts4_event_value;
            pair[0] = z;
            pair[1] = z;
            do {
                ts4_push_tagged_element_88648020(animset, e->take, e->weight, pair, z);
                e++;
            } while (e != end);
        }
    }
}
