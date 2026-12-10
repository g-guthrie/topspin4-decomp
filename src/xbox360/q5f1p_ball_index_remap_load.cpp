/* Swing_DLL.xex 0x888AFB28 (ball): fill an index remap table (self+0x1C, one word per entry of the
 * 36-name table of ts4_hash_table_index36_888AED50) from data. For every child of the handle's
 * 0x3B0C1019 node, the child's 0xFE11D138 name selects the slot and its 0x406089A4 name gives the
 * value (index in the 15-name table of ts4_hash_table_index15_888AECD0). Without that node a fixed
 * default mapping is written. Plain route. */
typedef unsigned int u32;

struct Q5f1pHIt;
struct Q5f1pHVal;
struct Q5f1pHObj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11();
    virtual u32 Next(Q5f1pHIt *it, u32 serial);                 /* slot 12 (+0x30) */
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19();
    virtual u32 Name(Q5f1pHVal *h, u32 id, u32 flag);           /* slot 20 (+0x50) */
};
struct Q5f1pHVal {
    Q5f1pHObj *obj;
    u32 id;
    u32 x;
    bool is_null() const { return obj == 0 || id == 0xFFFFF; }
    u32 name() { return obj->Name(this, id, 1); }
};
struct Q5f1pH {
    Q5f1pHObj *obj;
    u32 id;
    u32 x;
    Q5f1pH() { obj = 0; x = 0; id = 0xFFFFF; }
};
struct Q5f1pHIt {
    Q5f1pH h;
    u32 serial;
    void next() { serial = h.obj->Next(this, serial); }
};

extern "C" {
Q5f1pHVal *ts4_handle_forward_88610A48(Q5f1pHVal *out, Q5f1pHVal *src, u32 *key);
void ts4_checked_handle_from_ref_8860FF08(Q5f1pHIt *dst, const Q5f1pHVal *src);
Q5f1pHVal *ts4_handle_forward_cached_8860FE90(Q5f1pHVal *out, Q5f1pHIt *src);
Q5f1pHVal *ts4_handle_forward_88150770(Q5f1pHVal *out, Q5f1pHVal *src, u32 *key);
u32 ts4_hash_table_index36_888AED50(u32 name);
u32 ts4_hash_table_index15_888AECD0(u32 name);
}

struct Q5f1pIndexRemap {
    char pad_00[0x1C];
    u32 *table;                /* +0x1C */
};

/* Swing_DLL.xex 0x888AFB28 */
extern "C" void ts4_ball_index_remap_load_888AFB28(Q5f1pIndexRemap *self, Q5f1pHVal handle)
{
    u32 key = 0x3B0C1019;
    Q5f1pHVal root;
    ts4_handle_forward_88610A48(&root, &handle, &key);
    if (!root.is_null()) {
        Q5f1pHIt it;
        ts4_checked_handle_from_ref_8860FF08(&it, &root);
        Q5f1pHVal child;
        ts4_handle_forward_cached_8860FE90(&child, &it);
        while (!child.is_null()) {
            u32 k1 = 0xFE11D138;
            Q5f1pHVal a;
            u32 slot = ts4_hash_table_index36_888AED50(ts4_handle_forward_88150770(&a, &child, &k1)->name());
            u32 k2 = 0x406089A4;
            Q5f1pHVal b;
            self->table[slot] = ts4_hash_table_index15_888AECD0(ts4_handle_forward_88150770(&b, &child, &k2)->name());
            it.next();
            Q5f1pHVal t;
            child = *ts4_handle_forward_cached_8860FE90(&t, &it);
        }
    } else {
        self->table[2] = 5;
        self->table[3] = 4;
        self->table[0x18] = 0xe;
        self->table[0x1c] = 0xd;
        self->table[0x23] = 0xc;
        self->table[0x10] = 7;
        self->table[0x12] = 6;
        self->table[0x11] = 8;
        self->table[0x13] = 9;
        self->table[0x16] = 2;
        self->table[0x14] = 3;
        self->table[0x15] = 0;
        self->table[0x17] = 1;
        self->table[6] = 0xb;
        self->table[7] = 0xa;
    }
}
