/*
 * q5s_eng_element_dtor: scalar deleting destructor of the 0x41C-byte element class (vtable 0x880F4850).
 * The class layout repeats me_ts4_owner_dtor_886B14E0.cpp (same names, same vtables
 * ??_7TS4Element880F4850@@6B@ and ??_7TS4OwnerHandle880D7604@@6B@): an owner handle member at +0x24
 * whose dtor releases the owned object (+0x10 in the handle) through ts4_destroy_owned_object.
 * MATCH (LTCG route; plain /Oc also matches).
 */
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void ts4_tsu_cleanup_end(void *p);

static inline void release_owned(void **pp)
{
    if (*pp)
        ts4_destroy_owned_object(*pp);
}

struct TS4OwnerHandle880D7604 {
    void *w04[4];
    void *owned;                                 /* +0x10 */
    virtual ~TS4OwnerHandle880D7604() { release_owned(&owned); }
};

struct TS4Element880F4850 {
    TS4Element880F4850();
    virtual ~TS4Element880F4850() {}
    char p04[0x20];
    TS4OwnerHandle880D7604 handle;               /* +0x24 */
    char rest[0x41c - 0x24 - 0x18];
};

extern "C" TS4Element880F4850 *ts4_element880F4850_deleting_dtor_8826A020(TS4Element880F4850 *self, unsigned int flags)
{
    self->TS4Element880F4850::~TS4Element880F4850();
    if (flags & 1)
        ts4_tsu_cleanup_end(self);
    return self;
}
