/* Child handle by index (eng subsystem, Q5S r3e7): walk a checked-handle iterator built from parent (current = vslot 14,
 * next = vslot 12) until the current child is null or index children were skipped; when the current child is live, store
 * its provider-resolved word in *out. Returns the current child through the hidden result pointer.
 * Notes: the in-loop current() is an inline member returning a handle class with an empty user dtor (gives the
 * temporary-lifetime flag bit in r30); after the loop the out-of-line 0x8860FE90 is called on POD temporaries whose
 * null test reads obj as int (cmpwi). */
typedef unsigned int u32;

struct EngHIt;
struct EngHObj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10(); virtual void s11();
    virtual u32 Next(EngHIt *it, u32 serial);                      /* slot 12 (+0x30) */
    virtual void s13();
    virtual u32 Current(EngHIt *it, u32 serial, struct EngH *out);  /* slot 14 (+0x38) */
};

struct EngH {
    EngHObj *obj;
    u32 id;
    u32 x;
    EngH() { obj = 0; id = 0xFFFFF; x = 0; }
    ~EngH() {}
    bool is_null() const { return obj == 0 || id == 0xFFFFF; }
};

struct EngHIt {
    EngH h;
    u32 serial;
    EngHIt() { serial = 0xFFFFF; }
    EngH current()
    {
        EngH r;
        if (serial != 0xFFFFF)
            serial = h.obj->Current(this, serial, &r);
        return r;
    }
    void next() { serial = h.obj->Next(this, serial); }
};

struct EngRef {
    u32 v;
    EngRef() : v(0) {}
};

extern "C" void ts4_checked_handle_from_ref_8860FF08(EngHIt *dst, const EngH *src);
#ifdef _MSC_VER
typedef int EngPtrInt;
#else
typedef long EngPtrInt;
#endif
struct EngHVal {
    EngHObj *obj;
    u32 id;
    u32 x;
    bool is_null() const { return (EngPtrInt)obj == 0 || id == 0xFFFFF; }
};
extern "C" EngHVal *ts4_handle_forward_cached_8860FE90(EngHVal *out, EngHIt *src);
extern "C" EngRef ts4_resolve_ref_via_provider_8860A488(const EngHIt *src);

/* returns the child handle through the hidden result pointer ret */
extern "C" EngHVal *ts4_handle_child_at_88612020(EngHVal *ret, EngH parent, u32 index, u32 *out)
{
    EngHIt it;
    EngRef r;
    ts4_checked_handle_from_ref_8860FF08(&it, &parent);
    for (u32 i = 0; !it.current().is_null() && index != i; ++i)
        it.next();
    EngHVal t;
    if (!ts4_handle_forward_cached_8860FE90(&t, &it)->is_null()) {
        r = ts4_resolve_ref_via_provider_8860A488(&it);
        *out = r.v;
    }
    ts4_handle_forward_cached_8860FE90(ret, &it);
    return ret;
}
