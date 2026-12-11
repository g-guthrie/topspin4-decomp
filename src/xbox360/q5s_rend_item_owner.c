/* Renderer object of vtable lbl_880F2C00: owns a vector of 0x90-byte items at +0x80. LTCG route, /Oc. */
typedef unsigned char u8;

extern const float g_ts4_script_constants[];    /* [56] = 1/60 (0.016666668f) */

typedef struct Ts4RendItemOwner Ts4RendItemOwner;
typedef struct Ts4RendItemOwnerVt {
    void *slot_00[10];
    u8 (*is_active)(Ts4RendItemOwner *self);                    /* +0x28 V 886ECB70 */
    void *slot_2C[2];
    void (*remove_items)(Ts4RendItemOwner *self, int a, int b); /* +0x34 V 886ECB70: called (0, -1) when inactive with items */
    void (*add_items)(Ts4RendItemOwner *self, int a);           /* +0x38 V 886ECB70: called (0) when active without items */
    void *slot_3C[12];
    void (*advance)(Ts4RendItemOwner *self, float dt);          /* +0x6C V 886ECB70 */
} Ts4RendItemOwnerVt;
typedef struct Ts4RendItem90 { char pad_0000[0x90]; } Ts4RendItem90;
struct Ts4RendItemOwner {
    Ts4RendItemOwnerVt *vt;
    char pad_0004[0x7C];
    Ts4RendItem90 *items_begin; /* +0x80 V 886ECB70 */
    Ts4RendItem90 *items_end;   /* +0x84 V 886ECB70 */
};

#ifdef _MSC_VER
#define TS4_REND_INLINE static __inline
#else
#define TS4_REND_INLINE static inline
#endif
TS4_REND_INLINE u8 ts4_rend_item_owner_empty(Ts4RendItemOwner *self)
{
    return (int)(self->items_end - self->items_begin) == 0;
}

/* 0x886ECB70 (virtual slot +0x20 of lbl_880F2C00): advance by one 60 Hz frame, then bring the item list in
 * line with the active state: create items when active and empty, drop them when inactive and not empty. */
void ts4_rend_item_owner_refresh_886ECB70(Ts4RendItemOwner *self)
{
    self->vt->advance(self, g_ts4_script_constants[56]);
    if (self->vt->is_active(self)) {
        if (ts4_rend_item_owner_empty(self)) self->vt->add_items(self, 0);
    } else {
        if (!ts4_rend_item_owner_empty(self)) self->vt->remove_items(self, 0, -1);
    }
}
