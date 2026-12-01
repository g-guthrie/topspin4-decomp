/* Renderer: destructor bodies of objects that own engine-heap buffers (vector storage). Each installs the
 * class vtable, clears the class's instance pointer when it has one, releases the buffers last to first
 * and then runs the base destructor (inlined for the base with vtable lbl_880F3388).
 * The buffer release is the engine's inline "heap free": through the main heap (lbl_88D45B38) when it
 * exists, else CRT free. CRT free is declared __declspec(noalias) as in the MSVC headers: that is what lets
 * the compiler keep the heap pointer in a register across the free call and reload it only after the heap
 * call. LTCG route, /Oc. */
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#define TS4_REND_NOALIAS __declspec(noalias)
#else
#define TS4_REND_FI static inline
#define TS4_REND_NOALIAS
#endif

/* Vector storage: {begin, end, capacity end}; the third word is passed to the heap free. */
typedef struct Ts4RendHeapBuf {
    void *data;     /* +0x00 V 887239C0 */
    void *end;      /* +0x04 */
    int size;       /* +0x08 V 887239C0: third argument of the heap free */
} Ts4RendHeapBuf;

extern void *lbl_88D45B38;      /* main heap */
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, int size);     /* heap free */
extern TS4_REND_NOALIAS void fn_885651F8(void *data);                                   /* CRT free */
extern void ts4_destroy_owned_object(void *p);
extern void ts4_if_call_seq_lbl_880F21E8_88720080(void *self);  /* base destructor (vtable lbl_880F21E8) */
extern void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);  /* base destructor (vtable lbl_880F7EE4) */

extern char lbl_880F2C00[], lbl_880F2A80[], lbl_880F2420[], lbl_880F3388[], lbl_880F22E8[];
extern char lbl_880F21B4[], lbl_880F2280[];
extern void *lbl_88D45AD0;      /* instance pointer of the lbl_880F2A80 class */
extern void *lbl_88D45AC0;      /* instance pointer of the lbl_880F2420 class */
extern void *lbl_88D45A70;      /* instance pointer of the key module (q5s_rend_key_module.c) */

TS4_REND_FI void ts4_rend_heap_buf_free(Ts4RendHeapBuf *b)
{
    if (b->data) {
        if (lbl_88D45B38)
            ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b->data, b->size);
        else
            fn_885651F8(b->data);
    }
}

/* Item owner (vtable lbl_880F2C00, see q5s_rend_item_owner.c): two vectors. */
typedef struct Ts4RendItemOwnerD {
    void *vt;                   /* +0x00 V 887239C0 */
    char pad_0004[0x7C];
    Ts4RendHeapBuf items;       /* +0x80 V 887239C0 886ECB70 */
    char pad_008C[8];
    Ts4RendHeapBuf vec_94;      /* +0x94 V 887239C0 */
} Ts4RendItemOwnerD;

/* 0x887239C0 */
void ts4_rend_item_owner_dtor_887239C0(Ts4RendItemOwnerD *o)
{
    o->vt = lbl_880F2C00;
    ts4_rend_heap_buf_free(&o->vec_94);
    ts4_rend_heap_buf_free(&o->items);
    ts4_if_call_seq_lbl_880F21E8_88720080(o);
}

/* Singleton of vtable lbl_880F2A80 (instance lbl_88D45AD0): one vector at +0x80. */
typedef struct Ts4RendSingleVecObject {
    void *vt;                   /* +0x00 V 88720108 */
    char pad_0004[0x7C];
    Ts4RendHeapBuf vec_80;      /* +0x80 V 88720108 */
} Ts4RendSingleVecObject;

/* 0x88720108 */
void ts4_rend_single_vec_object_dtor_88720108(Ts4RendSingleVecObject *o)
{
    o->vt = lbl_880F2A80;
    lbl_88D45AD0 = 0;
    ts4_rend_heap_buf_free(&o->vec_80);
    ts4_if_call_seq_lbl_880F21E8_88720080(o);
}

/* Base class with vtable lbl_880F3388: one vector at +0x24 (constructor 0x88721F10). */
typedef struct Ts4RendVecBase {
    void *vt;                   /* +0x00 V 88720470 88720518 */
    char pad_0004[0x20];
    Ts4RendHeapBuf vec_24;      /* +0x24 V 88720470 88720518 */
} Ts4RendVecBase;

TS4_REND_FI void ts4_rend_vec_base_dtor(Ts4RendVecBase *o)
{
    o->vt = lbl_880F3388;
    ts4_rend_heap_buf_free(&o->vec_24);
}

/* Singleton of vtable lbl_880F2420 (instance lbl_88D45AC0), derived from Ts4RendVecBase. */
typedef struct Ts4RendVecObject2420 {
    Ts4RendVecBase base;
    char pad_0030[0x84 - 0x30];
    Ts4RendHeapBuf vec_84;      /* +0x84 V 88720470 */
} Ts4RendVecObject2420;

/* 0x88720470 */
void ts4_rend_vec_object_2420_dtor_88720470(Ts4RendVecObject2420 *o)
{
    o->base.vt = lbl_880F2420;
    lbl_88D45AC0 = 0;
    ts4_rend_heap_buf_free(&o->vec_84);
    ts4_rend_vec_base_dtor(&o->base);
}

/* Class of vtable lbl_880F22E8, derived from Ts4RendVecBase. */
typedef struct Ts4RendVecObject22E8 {
    Ts4RendVecBase base;
    char pad_0030[0x44 - 0x30];
    Ts4RendHeapBuf vec_44;      /* +0x44 V 88720518 */
} Ts4RendVecObject22E8;

/* 0x88720518 */
void ts4_rend_vec_object_22e8_dtor_88720518(Ts4RendVecObject22E8 *o)
{
    o->base.vt = lbl_880F22E8;
    ts4_rend_heap_buf_free(&o->vec_44);
    ts4_rend_vec_base_dtor(&o->base);
}

/* Key module (vtable lbl_880F21B4, instance lbl_88D45A70): the key vector of q5s_rend_key_module.c at
 * +0x54, a second vector at +0x64 and an owned object at +0x34. */
typedef struct Ts4KeyModuleD {
    void *vt;                   /* +0x00 V 88721E38 */
    char pad_0004[0x30];
    void *owned_34;             /* +0x34 V 88721E38 */
    char pad_0038[0x1C];
    Ts4RendHeapBuf keys;        /* +0x54 V 88721E38 886ED5B0 */
    char pad_0060[4];
    Ts4RendHeapBuf vec_64;      /* +0x64 V 88721E38 */
} Ts4KeyModuleD;

/* 0x88721E38 */
void ts4_key_module_dtor_88721E38(Ts4KeyModuleD *o)
{
    o->vt = lbl_880F21B4;
    lbl_88D45A70 = 0;
    ts4_rend_heap_buf_free(&o->vec_64);
    ts4_rend_heap_buf_free(&o->keys);
    ts4_destroy_owned_object(o->owned_34);
    ts4_if_call_seq_lbl_880F7EE4_88617D28(o);
}

/* Class of vtable lbl_880F2280: four vectors, no base destructor. */
typedef struct Ts4RendVec4Object {
    void *vt;                   /* +0x00 V 8873AFF0 */
    char pad_0004[0x14];
    Ts4RendHeapBuf vec_18;      /* +0x18 V 8873AFF0 */
    char pad_0024[4];
    Ts4RendHeapBuf vec_28;      /* +0x28 V 8873AFF0 */
    char pad_0034[4];
    Ts4RendHeapBuf vec_38;      /* +0x38 V 8873AFF0 */
    char pad_0044[4];
    Ts4RendHeapBuf vec_48;      /* +0x48 V 8873AFF0 */
} Ts4RendVec4Object;

/* 0x8873AFF0 */
void ts4_rend_vec4_object_dtor_8873AFF0(Ts4RendVec4Object *o)
{
    o->vt = lbl_880F2280;
    ts4_rend_heap_buf_free(&o->vec_48);
    ts4_rend_heap_buf_free(&o->vec_38);
    ts4_rend_heap_buf_free(&o->vec_28);
    ts4_rend_heap_buf_free(&o->vec_18);
}
