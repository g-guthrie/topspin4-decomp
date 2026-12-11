/* First enabled child (eng subsystem, Q5S r3e7): walk the children of parent with the checked-handle iterator
 * (current = vslot 14, next = vslot 12) and return the first child whose 0xFE11D138 value is 0x94E7819E and whose
 * 0x7210AD0F bool is set (the returned handle is that bool's handle); null handle when none.
 * The u32 read result goes into its own local (stack slot before the second key). */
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
    EngH() { obj = 0; x = 0; id = 0xFFFFF; }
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

struct EngXKey {
    u32 v;
    EngXKey(u32 x) : v(x) {}
};

extern "C" void ts4_checked_handle_from_ref_8860FF08(EngHIt *dst, const EngH *src);
struct EngHVal { EngHObj *obj; u32 id; u32 x; };
extern "C" EngHVal *ts4_handle_forward_88150770(EngHVal *out, EngH *src, u32 *key);
extern "C" EngXKey ts4_xdata_get_u32_88169350(EngHVal *r);
extern "C" unsigned char ts4_gp0_xdata_get_bool_88163C60(EngHVal *r);

extern "C" EngHVal *ts4_find_enabled_child_8863C068(EngHVal *ret, const EngH *parent)
{
    ret->obj = 0;
    ret->x = 0;
    ret->id = 0xFFFFF;
    EngHIt it;
    ts4_checked_handle_from_ref_8860FF08(&it, parent);
    for (;;) {
        EngH child = it.current();
        if (child.is_null())
            break;
        u32 k1 = 0xFE11D138;
        EngHVal a;
        ts4_handle_forward_88150770(&a, &child, &k1);
        EngXKey v = ts4_xdata_get_u32_88169350(&a);
        if (v.v == 0x94E7819E) {
            u32 k2 = 0x7210AD0F;
            EngHVal b;
            ts4_handle_forward_88150770(&b, &child, &k2);
            if (ts4_gp0_xdata_get_bool_88163C60(&b)) {
                *ret = b;
                break;
            }
        }
        it.next();
    }
    return ret;
}
