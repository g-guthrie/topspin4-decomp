/* Renderer: split-screen view object (vtable lbl_880F212C). Constructor and the two "bind" virtuals
 * (slots 1 and 2): full-width view with camera slot 0, right-half view with camera slot 1. LTCG route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef signed char s8;

/* RHI / video object at lbl_88D45A4C (renderer-map.md 1.1): back-buffer size. */
typedef struct Ts4RendVideo {
    char pad_0000[0x64];
    u32 width;      /* +0x64 V 886EE6E0 886F9A60 886F99C8 */
    u32 height;     /* +0x68 V 886EE6E0 886F9A60 886F99C8 */
} Ts4RendVideo;

/* {key, index} pair of the scene parameter map. */
typedef struct Ts4RendIdPair {
    u32 key;        /* +0x00 V 886F9A60 */
    int value;      /* +0x04 V 886F9A60 */
} Ts4RendIdPair;
typedef struct Ts4RendIdMap {
    Ts4RendIdPair *first;   /* +0x00 V 886F9A60 */
    Ts4RendIdPair *last;    /* +0x04 V 886F9A60 */
} Ts4RendIdMap;
/* 0x44-byte scene parameter entry; +8 receives the camera of the bound view. */
typedef struct Ts4RendParamEntry {
    char pad_0000[8];
    int camera;             /* +0x08 V 886F9A60 886F99C8 */
    char pad_000c[0x38];
} Ts4RendParamEntry;
/* Object at g_Display+0x10: parameter map, entry array and the two per-player cameras. */
typedef struct Ts4RendParamTable {
    void *vt;
    Ts4RendIdMap map;               /* +0x04 V 886F9A60 */
    char pad_000c[0x18];
    Ts4RendParamEntry *entries;     /* +0x24 V 886F9A60 */
    char pad_0028[0x2c];
    int camera_a;                   /* +0x54 V 886F9A60 */
    int camera_b;                   /* +0x58 V 886F99C8 */
} Ts4RendParamTable;
typedef struct Ts4RendDisplayParams {
    char pad_0000[0x10];
    Ts4RendParamTable *params;      /* +0x10 V 886F9A60 886F99C8 */
} Ts4RendDisplayParams;

extern Ts4RendDisplayParams *lbl_88D45AD4;  /* g_Display */
extern Ts4RendVideo *lbl_88D45A4C;
extern void *lbl_880F212C;                  /* vtable of the view class */

/* Leading state block of the view (+4..+0x17). */
typedef struct Ts4RendViewHead {
    u8 mode : 7;    /* +0x04 V 886EE6E0: set to 0x30 */
    u8 keep : 1;    /* +0x04 V 886EE6E0: low bit, left alone by the constructor */
    s8 slot;        /* +0x05 V 886EE6E0: -1 */
    u8 flag_06;     /* +0x06 V 886EE6E0 */
    int f_08;       /* +0x08 V 886EE6E0: -1 */
    int f_0c;       /* +0x0C V 886EE6E0: -1 */
    int f_10;       /* +0x10 V 886EE6E0 */
    int f_14;       /* +0x14 V 886EE6E0 */
} Ts4RendViewHead;
typedef struct Ts4RendSplitView {
    void *vt;               /* +0x00 V 886EE6E0 */
    Ts4RendViewHead head;   /* +0x04 */
    char pad_0018[0x18];
    int f_30;               /* +0x30 V 886EE6E0: 1 */
    u32 x;                  /* +0x34 V 886F9A60 886F99C8: left edge */
    u32 width;              /* +0x38 V 886F9A60 886F99C8 */
    u32 height;             /* +0x3C V 886F9A60 886F99C8 */
    u32 f_40;               /* +0x40 V 886EE6E0: back-buffer width at construction */
} Ts4RendSplitView;

#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#else
#define TS4_REND_FI static inline
#endif

TS4_REND_FI void ts4_rend_view_head_init(Ts4RendViewHead *h)
{
    h->mode = 0x30;
    h->slot = -1;
    h->flag_06 = 0;
    h->f_08 = -1;
    h->f_0c = -1;
    h->f_10 = 0;
    h->f_14 = 0;
}
TS4_REND_FI Ts4RendIdPair *ts4_rend_id_find(Ts4RendIdPair *it, Ts4RendIdPair *end, u32 key)
{
    for (; it != end; ++it) {
        if (it->key == key) break;
    }
    return it;
}
TS4_REND_FI int ts4_rend_id_lookup(Ts4RendIdMap *map, u32 key)
{
    Ts4RendIdPair *it = ts4_rend_id_find(map->first, map->last, key);
    if (it != map->last) return it->value;
    return -1;
}

/* 0x886EE6E0: constructor: full back-buffer view. */
Ts4RendSplitView *ts4_rend_split_view_ctor_886EE6E0(Ts4RendSplitView *v)
{
    v->vt = &lbl_880F212C;
    ts4_rend_view_head_init(&v->head);
    v->f_30 = 1;
    v->x = 0;
    v->width = lbl_88D45A4C->width;
    v->height = lbl_88D45A4C->height;
    v->f_40 = lbl_88D45A4C->width;
    return v;
}

/* 0x886F9A60 (vtable slot 1): full-width view; the scene's 0x496663FF parameter gets camera A. */
int ts4_rend_split_view_bind_full_886F9A60(Ts4RendSplitView *v)
{
    Ts4RendVideo *video;
    Ts4RendDisplayParams *display;
    int i;
    v->x = 0;
    video = lbl_88D45A4C;
    display = lbl_88D45AD4;
    v->width = video->width;
    v->height = video->height;
    i = ts4_rend_id_lookup(&display->params->map, 0x496663FF);
    display->params->entries[i].camera = display->params->camera_a;
    return 1;
}

/* 0x886F99C8 (vtable slot 2): right half of the back buffer; the 0x496663FF parameter gets camera B. */
int ts4_rend_split_view_bind_right_886F99C8(Ts4RendSplitView *v)
{
    Ts4RendVideo *video;
    Ts4RendDisplayParams *display;
    int i;
    video = lbl_88D45A4C;
    display = lbl_88D45AD4;
    v->x = video->width >> 1;
    v->width = video->width >> 1;
    v->height = video->height;
    i = ts4_rend_id_lookup(&display->params->map, 0x496663FF);
    display->params->entries[i].camera = display->params->camera_b;
    return 1;
}
