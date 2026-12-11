/* nearmiss: 18 off (perm best 18); handle copy load order (+0x18,+0x1c,+0x20), forced-level select loads cur before the branch, Sel temp load/store order */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f1lHandle {
    void *obj; u32 id; u32 extra;
    
    bool is_null() const { return obj == 0 || id == 0xFFFFF; }
};
struct Q5f1lSel { u32 a, b, c; int level;
    Q5f1lSel(u32 b_, u32 a_, int l_, u32 c_) { b = b_; a = a_; level = l_; c = c_; } };
struct Q5f1lEntry {
    char pad0[0xC];
    u32 fc, f10, f14;
    Q5f1lHandle h;
    char pad24[0xC];
    int level;
    char pad34[8];
    u32 f3c;
    char pad40[8];
    u32 dirty;
    int wanted;
    void set_level(int v) { level = v; }
};
struct Q5f1lOwner {
    char pad0[0x240];
    char list[0x248];
    Q5f1lEntry *cur;
    char pad48c[8];
    int level;
    char pad498[4];
    u8 enabled;
    u8 pad49d;
    u8 forced;
};
extern "C" u8 lbl_88C4589D;
extern "C" int ts4_gp0_xdata_get_int32_88163D18(Q5f1lHandle *h);
extern "C" void ts4_if_get_u32_off8_8827A370(void *list, Q5f1lSel *sel);

extern "C" void ts4_owner_set_entry_8863B7B8(Q5f1lOwner *self, Q5f1lEntry *e, bool forced)
{
    Q5f1lEntry *old = self->cur;
    self->forced = forced;
    self->cur = e;
    bool none = true;
    if (e) {
        if (self->enabled && self->level != e->level) {
            Q5f1lHandle h = e->h;
            if (lbl_88C4589D && !forced) {
                if (!h.is_null()) {
                    int v = ts4_gp0_xdata_get_int32_88163D18(&h);
                    self->cur->wanted = v;
                    if (ts4_gp0_xdata_get_int32_88163D18(&h) > 5000) {
                        if (self->level < 5000) self->level = 7000;
                    } else {
                        self->level = 500;
                    }
                }
            } else if (!lbl_88C4589D) {
                if (!h.is_null())
                    self->cur->wanted = ts4_gp0_xdata_get_int32_88163D18(&h);
            }
            self->cur->level = (!forced) ? self->level : -10000;
            if (self->cur->wanted != self->cur->level) {
                self->cur->dirty = 1;
                Q5f1lSel s(self->cur->f10, self->cur->fc, self->cur->level, self->cur->f14);
                ts4_if_get_u32_off8_8827A370(self->list, &s);
                self->cur->f3c = 1;
            }
        }
        none = false;
    }
    if (none && self->enabled && old && !forced)
        self->level += 20;
}
