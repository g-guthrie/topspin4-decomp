/* nmo4 2026-12-02: MATCHED in src/xbox360/q5s_nmo4_nm_rend_slot_owner_dtor.c (LTCG /Oc, no context): Ts4RendOwnedPtr *h = &o->owned_110 taken before the two stores; this draft can go. */
/* nearmiss: 8 off (LTCG /Oc, empty context); same blocker as the escalated sisters 0x88720B70/0x88720E48:
 * with the instance pointer as a plain global the register numbering is the target's (li r11,0 allocated
 * first) but the owned_110 load is scheduled before the two stores; with the instance pointer made
 * may-alias (declared as an array, or its address taken anywhere in the unit) the load stays after the
 * stores but the zero is allocated last (7 off). Clearing first in source gives 3 off (lis pair and stores
 * swapped). Needs: a form that pins the argument load after the stores without making the global aliased.
 * Everything from the second call on (slot array loop, base destructor) matches. */
/* Renderer: destructor of the singleton with vtable lbl_880F24B0 (instance lbl_88D45ABC). It owns two
 * objects, a range of items and an inline array of four 0x2C-byte slot objects (vtable lbl_880F2480),
 * and derives from the one-vector base class (vtable lbl_880F3388, see q5s_rend_dtor_heapbuf.c).
 * CRT free is __declspec(noalias) as in the MSVC headers. LTCG route, /Oc. */
#ifdef _MSC_VER
#define TS4_REND_FI static __forceinline
#define TS4_REND_NOALIAS __declspec(noalias)
#else
#define TS4_REND_FI static inline
#define TS4_REND_NOALIAS
#endif

/* Vector storage: {begin, end, capacity end}; the third word is passed to the heap free. */
typedef struct Ts4RendHeapBuf {
    void *data;     /* +0x00 V 887205F0 */
    void *end;      /* +0x04 */
    int size;       /* +0x08 V 887205F0: third argument of the heap free */
} Ts4RendHeapBuf;

/* Slot object of the inline array: only its vtable is touched here. */
typedef struct Ts4RendSlot2480 {
    void *vt;                   /* +0x00 V 887205F0 */
    char pad_0004[0x28];
} Ts4RendSlot2480;

/* Item range followed by the four slots. */
typedef struct Ts4RendSlotBlock {
    void *begin;                /* +0x00 V 887205F0 */
    void *end;                  /* +0x04 V 887205F0 */
    Ts4RendSlot2480 slots[4];   /* +0x08 V 887205F0 */
} Ts4RendSlotBlock;

/* Owning pointer member: its destructor destroys the object. */
typedef struct Ts4RendOwnedPtr {
    void *p;                    /* +0x00 V 887205F0 */
} Ts4RendOwnedPtr;

typedef struct Ts4RendSlotOwner {
    void *vt;                   /* +0x000 V 887205F0 */
    char pad_0004[0x20];
    Ts4RendHeapBuf vec_24;      /* +0x024 V 887205F0 */
    char pad_0030[0x14];
    Ts4RendSlotBlock block;     /* +0x044 V 887205F0 */
    char pad_00FC[4];
    Ts4RendOwnedPtr owned_100;  /* +0x100 V 887205F0 */
    char pad_0104[0xC];
    Ts4RendOwnedPtr owned_110;  /* +0x110 V 887205F0 */
} Ts4RendSlotOwner;

extern void *lbl_88D45B38;      /* main heap */
extern void ts4_if_call_seq_fn_881F04B8_886131F0(void *heap, void *data, int size);     /* heap free */
extern TS4_REND_NOALIAS void fn_885651F8(void *data);                                   /* CRT free */
extern void ts4_destroy_owned_object(void *p);
extern void ts4_loop_get_u32_off0_88233460(void *first, void *last);    /* destroy range */

extern char lbl_880F24B0[], lbl_880F2480[], lbl_880F3388[];
extern void *lbl_88D45ABC;      /* instance pointer of the lbl_880F24B0 class */

TS4_REND_FI void ts4_rend_heap_buf_free(Ts4RendHeapBuf *b)
{
    if (b->data) {
        if (lbl_88D45B38)
            ts4_if_call_seq_fn_881F04B8_886131F0(lbl_88D45B38, b->data, b->size);
        else
            fn_885651F8(b->data);
    }
}

TS4_REND_FI void ts4_rend_owned_ptr_dtor(Ts4RendOwnedPtr *h)
{
    ts4_destroy_owned_object(h->p);
}

TS4_REND_FI void ts4_rend_slot_block_dtor(Ts4RendSlotBlock *b)
{
    Ts4RendSlot2480 *p;
    int n;
    ts4_loop_get_u32_off0_88233460(b->begin, b->end);
    p = b->slots + 4;
    n = 4;
    do {
        p--;
        p->vt = lbl_880F2480;
    } while (--n);
}

/* 0x887205F0 */
void ts4_rend_slot_owner_dtor_887205F0(Ts4RendSlotOwner *o)
{
    o->vt = lbl_880F24B0;
    lbl_88D45ABC = 0;
    ts4_rend_owned_ptr_dtor(&o->owned_110);
    ts4_rend_owned_ptr_dtor(&o->owned_100);
    ts4_rend_slot_block_dtor(&o->block);
    o->vt = lbl_880F3388;
    ts4_rend_heap_buf_free(&o->vec_24);
}
