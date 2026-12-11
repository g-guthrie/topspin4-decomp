/* Renderer object of vtable lbl_880F2C00 (same class as q5s_rend_item_owner.c): after the per-frame
 * refresh, split its 0x90-byte items into draw batches of 28. LTCG route, /Oc. */
typedef unsigned int u32;

/* 0x90-byte item; the first item of each batch carries the batch's item count. */
typedef struct Ts4RendBatchItem {
    char pad_0000[0x80];
    u32 batch_count;        /* +0x80 V 886EDE88 */
    char pad_0084[0xC];
} Ts4RendBatchItem;

typedef struct Ts4RendItemBatchOwner {
    void *vt;
    char pad_0004[0x44];
    int source;                     /* +0x48 V 886EDE88: -1 = nothing to draw */
    char pad_004c[4];
    u32 draw_count;                 /* +0x50 V 886EDE88: items to draw */
    Ts4RendBatchItem *draw_items;   /* +0x54 V 886EDE88 */
    char pad_0058[0x18];
    u32 full_batches;               /* +0x70 V 886EDE88 */
    u32 batch_size;                 /* +0x74 V 886EDE88: 28 once there are items */
    u32 last_batch_count;           /* +0x78 V 886EDE88 */
    char pad_007c[4];
    Ts4RendBatchItem *items_begin;  /* +0x80 V 886ECB70 */
    Ts4RendBatchItem *items_end;    /* +0x84 V 886ECB70 */
} Ts4RendItemBatchOwner;

extern void ts4_rend_item_owner_refresh_886ECB70(Ts4RendItemBatchOwner *self);

/* 0x886EDE88 */
void ts4_rend_item_owner_build_batches_886EDE88(Ts4RendItemBatchOwner *self)
{
    u32 n;
    ts4_rend_item_owner_refresh_886ECB70(self);
    n = 0;
    if (self->source != -1) n = (u32)(self->items_end - self->items_begin);
    self->draw_count = n;
    self->full_batches = 0;
    self->batch_size = 0;
    self->last_batch_count = 0;
    self->draw_items = self->items_begin;
    if (n != 0) {
        Ts4RendBatchItem *base = self->draw_items;
        u32 per = 28;
        u32 full = n / per;
        u32 rem = n % 28;
        u32 i;
        if (full != 0) {
            for (i = 0; i < full; i++) base[i * 28].batch_count = per;
        }
        if (rem != 0) base[full * 28].batch_count = rem;
        self->full_batches = full;
        self->last_batch_count = rem;
        self->batch_size = per;
    }
}

/* Sister class (0x8871AAC8): one inline 0x50-byte item at +0x80, batches of 51; the first item of a batch
 * carries the count at +0x24. */
typedef unsigned char u8;
typedef struct Ts4RendSingleItemOwner Ts4RendSingleItemOwner;
typedef struct Ts4RendBatchItem50 {
    char pad_0000[0x24];
    u32 batch_count;        /* +0x24 V 8871AAC8 */
    char pad_0028[0x28];
} Ts4RendBatchItem50;
typedef struct Ts4RendSingleItemOwnerVt {
    void *slot_00[10];
    u8 (*is_active)(Ts4RendSingleItemOwner *self);  /* +0x28 V 8871AAC8 */
} Ts4RendSingleItemOwnerVt;
struct Ts4RendSingleItemOwner {
    Ts4RendSingleItemOwnerVt *vt;   /* +0x00 V 8871AAC8 */
    char pad_0004[0x44];
    int source;                     /* +0x48 V 8871AAC8 */
    char pad_004c[4];
    u32 draw_count;                 /* +0x50 V 8871AAC8: 1 when active with a source */
    Ts4RendBatchItem50 *draw_items; /* +0x54 V 8871AAC8 */
    char pad_0058[0x18];
    u32 full_batches;               /* +0x70 V 8871AAC8 */
    u32 batch_size;                 /* +0x74 V 8871AAC8: 51 */
    u32 last_batch_count;           /* +0x78 V 8871AAC8 */
    char pad_007c[4];
    Ts4RendBatchItem50 item;        /* +0x80 V 8871AAC8 */
};

extern void fn_88716770(Ts4RendSingleItemOwner *self);  /* per-frame refresh of this class (unmatched) */

/* 0x8871AAC8 */
void ts4_rend_single_item_build_batches_8871AAC8(Ts4RendSingleItemOwner *self)
{
    u32 n;
    fn_88716770(self);
    n = (self->source != -1 && self->vt->is_active(self)) ? 1 : 0;
    self->draw_count = n;
    self->full_batches = 0;
    self->draw_items = &self->item;
    self->batch_size = 0;
    self->last_batch_count = 0;
    if (n != 0) {
        Ts4RendBatchItem50 *base = self->draw_items;
        u32 per = 51;
        u32 full = n / per;
        u32 rem = n % 51;
        u32 i;
        if (full != 0) {
            for (i = 0; i < full; i++) base[i * 51].batch_count = per;
        }
        if (rem != 0) base[full * 51].batch_count = rem;
        self->full_batches = full;
        self->last_batch_count = rem;
        self->batch_size = per;
    }
}
