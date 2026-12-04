/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): build a 16-byte checked handle from a {obj, id, x} reference
 * (eng subsystem, Q5S round 3). Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c.
 * Spec: work/specs/Q5S/q5s_eng_handle_copy.json.
 *
 * A null reference (obj 0 or id 0xFFFFF) gives {0, 0xFFFFF, 0, 0xFFFFF}; otherwise the reference is copied
 * and the serial comes from the object's vtable slot 11 (+0x2C). The null test reads obj as int (cmpwi);
 * the null reference is built in a local and copied (two separate li 0, serial stored first).
 */
typedef unsigned int u32;
#ifdef _MSC_VER
typedef int Ts4PtrInt;                          /* 32-bit pointers on the target: cmpwi */
#else
typedef long Ts4PtrInt;                         /* host syntax check only */
#endif

struct Ts4HandleObj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void s10();
    virtual u32 Serial();                        /* slot 11 (+0x2C) */
};

struct Ts4HandleRef {
    Ts4HandleObj *obj;                           /* +0x00 */
    u32 id;                                      /* +0x04 0xFFFFF = none */
    u32 x;                                       /* +0x08 */
    bool is_null() const { return (Ts4PtrInt)obj == 0 || id == 0xFFFFF; }
};

struct Ts4CheckedHandle {
    Ts4HandleRef ref;                            /* +0x00 */
    u32 serial;                                  /* +0x0C */
};

/* Swing_DLL.xex 0x8860FF08 */
extern "C" void ts4_checked_handle_from_ref_8860FF08(Ts4CheckedHandle *dst, const Ts4HandleRef *src)
{
    if (!src->is_null()) {
        dst->ref = *src;
        dst->serial = src->obj->Serial();
    } else {
        dst->serial = 0xFFFFF;
        Ts4HandleRef n;
        n.id = 0xFFFFF;
        n.obj = 0;
        n.x = 0;
        dst->ref = n;
    }
}
