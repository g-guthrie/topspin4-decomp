/* Swing_DLL.xex 0x889274A8: create an item through the factory registered under 0x471E936A (lbl_88D45B20),
 * initialise it (slot 15: init(b, a, 0, 0, 0)) and add it to the owner's ref list (889273A8). Returns the
 * item, or 0 when the owner has no list (+4) or when init/add fails (the item is then shut down, slot 5, and
 * destroyed, slot 0 with flag 1).
 * Codegen note: the failure cleanup is written twice, once per failing step; the original's
 * `mr r3,r31; b <shared tail>` stub after the init test is the tail-merge of the two copies. One shared
 * cleanup (`if (!init || !add)`, an ok flag, goto-style returns) lays the blocks out differently. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f2fGlItem {
    virtual void destroy(int flags);
    virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void shutdown();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual bool init(u32 a, u32 b, u32 c, u32 d, u32 e);
};
struct Q5f2fGlFactory {
    virtual void v00();
    virtual Q5f2fGlItem *create();
};
struct Q5f2fGlRefOwner { u32 f0; void *list; };
extern "C" {
extern void *lbl_88D45B20;
Q5f2fGlFactory *ts4_find_by_key_or_default_8816D220(void *reg, u32 key);
int ts4_glue_ref_list_add_889273A8(Q5f2fGlRefOwner *self, Q5f2fGlItem *item);

Q5f2fGlItem *ts4_glue_owner_create_item_889274A8(Q5f2fGlRefOwner *self, u32 a, u32 b)
{
    Q5f2fGlItem *result = 0;
    if (self->list != 0) {
        Q5f2fGlFactory *fac = ts4_find_by_key_or_default_8816D220(lbl_88D45B20, 0x471E936A);
        Q5f2fGlItem *item;
        if (fac == 0)
            item = 0;
        else
            item = fac->create();
        if (!item->init(b, a, 0, 0, 0)) {
            item->shutdown();
            item->destroy(1);
            result = 0;
        } else if (!(u8)ts4_glue_ref_list_add_889273A8(self, item)) {
            item->shutdown();
            item->destroy(1);
            result = 0;
        } else {
            result = item;
        }
    }
    return result;
}
}
