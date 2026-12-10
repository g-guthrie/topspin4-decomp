/* 0x8863DB48: find the child of parent whose table entry is named name. The
 * table is a relative array of 8-byte entries; each entry points (self
 * relative) at a record whose relative name string sits at +0x60. The checked
 * handle iterator built from parent is advanced (vslot 12) in step with the
 * table; on a name match the iterator's current handle (0x8860FE90) is
 * returned through the hidden result pointer, otherwise a null handle. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5f1jHIt;
struct Q5f1jHObj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11();
    virtual u32 Next(Q5f1jHIt *it, u32 serial); /* slot 12 (+0x30) */
};
struct Q5f1jH {
    Q5f1jHObj *obj;
    u32 id;
    u32 x;
};
struct Q5f1jHR {
    Q5f1jHObj *obj;
    u32 id;
    u32 x;
    Q5f1jHR() { obj = 0; x = 0; id = 0xFFFFF; }
};
struct Q5f1jHIt {
    Q5f1jH h;
    u32 serial;
    Q5f1jHIt() { h.obj = 0; h.x = 0; h.id = 0xFFFFF; serial = 0xFFFFF; }
    void next() { serial = h.obj->Next(this, serial); }
};
extern "C" char lbl_880C1320[];
struct Q5f1jRelStr {
    int off;
    const char *get() const { return off != -1 ? (const char *)this + off : lbl_880C1320; }
};
struct Q5f1jEntry {
    int off;
    u32 pad4;
    const Q5f1jRelStr *name() const { return (const Q5f1jRelStr *)((const char *)this + off + 0x60); }
};
struct Q5f1jTable {
    int off;
    u32 count;
    Q5f1jEntry *begin()
    {
        Q5f1jEntry *p = 0;
        if (off != -1) p = (Q5f1jEntry *)((char *)this + off);
        return p;
    }
    Q5f1jEntry *end()
    {
        Q5f1jEntry *p = 0;
        if (off != -1) p = (Q5f1jEntry *)((char *)this + off + count * 8);
        return p;
    }
};
extern "C" void ts4_checked_handle_from_ref_8860FF08(Q5f1jHIt *dst, const Q5f1jH *src);
extern "C" Q5f1jH *ts4_handle_forward_cached_8860FE90(Q5f1jH *out, Q5f1jHIt *src);
extern "C" u8 ts4_str_equal_88639D48(const char *a, const char *b);

extern "C" Q5f1jHR ts4_handle_child_by_name_8863DB48(Q5f1jH parent, Q5f1jTable *table, const char *name)
{
    Q5f1jHIt it;
    ts4_checked_handle_from_ref_8860FF08(&it, &parent);
    Q5f1jHR ret;
    Q5f1jEntry *end = table->end();
    for (Q5f1jEntry *e = table->begin(); end != e; ++e, it.next()) {
        if (ts4_str_equal_88639D48(e->name()->get(), name)) {
            Q5f1jH t;
            Q5f1jH c = *ts4_handle_forward_cached_8860FE90(&t, &it);
            ret.obj = c.obj; ret.id = c.id; ret.x = c.x;
            return ret;
        }
    }
    return ret;
}
