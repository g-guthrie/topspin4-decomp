/* 0x888CD3D8: walk the children of the global root handle (checked-handle iterator: current = vslot 14,
 * next = vslot 12); for every child of type 0xEB3032A7 with a 0x0A4AC1E8 value read that value's handle
 * and query its service (slot 10, mode 1); returns the last query result. */
typedef unsigned int u32;

struct Q5sWorldRootQ_It;
struct Q5sWorldRootQ_H;
struct Q5sWorldRootQ_Obj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual u32 Query(void *h, u32 id, u32 mode);                             /* slot 10 (+0x28) */
    virtual void s11();
    virtual u32 Next(Q5sWorldRootQ_It *it, u32 serial);                       /* slot 12 (+0x30) */
    virtual void s13();
    virtual u32 Current(Q5sWorldRootQ_It *it, u32 serial, Q5sWorldRootQ_H *out); /* slot 14 (+0x38) */
};

struct Q5sWorldRootQ_H {
    Q5sWorldRootQ_Obj *obj;
    u32 id;
    u32 x;
    Q5sWorldRootQ_H() { obj = 0; x = 0; id = 0xFFFFF; }
    ~Q5sWorldRootQ_H() {}
    bool is_null() const { return obj == 0 || id == 0xFFFFF; }
};

struct Q5sWorldRootQ_It {
    Q5sWorldRootQ_H h;
    u32 serial;
    Q5sWorldRootQ_It() { serial = 0xFFFFF; }
    Q5sWorldRootQ_H current()
    {
        Q5sWorldRootQ_H r;
        if (serial != 0xFFFFF)
            serial = h.obj->Current(this, serial, &r);
        return r;
    }
    void next() { serial = h.obj->Next(this, serial); }
};

struct Q5sWorldRootQ_Val {
    Q5sWorldRootQ_Obj *obj;
    u32 id;
    u32 x;
    bool is_null() const { return obj == 0 || id == 0xFFFFF; }
};

struct Q5sWorldRootQ_Globals {
    char pad0[0x2D0];
    Q5sWorldRootQ_Val root;
};

extern "C" Q5sWorldRootQ_Globals *lbl_88D45A60;
extern "C" void ts4_checked_handle_from_ref_8860FF08(Q5sWorldRootQ_It *dst, const Q5sWorldRootQ_Val *src);
extern "C" u32 *ts4_handle_release_881506A0(u32 *out, Q5sWorldRootQ_H *h);
extern "C" Q5sWorldRootQ_Val *ts4_handle_forward_88150770(Q5sWorldRootQ_Val *out, Q5sWorldRootQ_H *src, u32 *key);
extern "C" Q5sWorldRootQ_Val *ts4_reader_read_handle_881B3268(Q5sWorldRootQ_Val *out, Q5sWorldRootQ_Val *r);

extern "C" u32 ts4_world_root_children_query_888CD3D8(void)
{
    Q5sWorldRootQ_It it;
    Q5sWorldRootQ_Val root = lbl_88D45A60->root;
    u32 result = 0;
    ts4_checked_handle_from_ref_8860FF08(&it, &root);
    for (;;) {
        Q5sWorldRootQ_H child = it.current();
        if (child.is_null())
            break;
        u32 type;
        if (*ts4_handle_release_881506A0(&type, &child) == 0xEB3032A7) {
            u32 key = 0x0A4AC1E8;
            Q5sWorldRootQ_Val a;
            ts4_handle_forward_88150770(&a, &child, &key);
            if (!a.is_null()) {
                Q5sWorldRootQ_Val h;
                ts4_reader_read_handle_881B3268(&h, &a);
                result = h.obj->Query(&h, h.id, 1);
            }
        }
        it.next();
    }
    return result;
}
