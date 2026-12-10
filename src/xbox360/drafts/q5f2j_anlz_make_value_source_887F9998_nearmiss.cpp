/* nearmiss: 29 off, size 0x260 vs 0x268 (perm not run); target keeps the null test of the created object after the
 * store to +4 (mr r31,r3; stw r30,4(r3); cmplwi r3,0; beq) and loads the view offset into r5 before the target
 * test; here the compiler drops the null test once the store dereferences the pointer. Plain and LTCG /Oc same.
 * Swing_DLL.xex 0x887F9998 (anlz): build a typed value source (bool/word/int/id/float) for an xdata view. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f2jVbHandle { u32 a, b, c; };
struct Q5f2jVbKey { u32 v; };
struct Q5f2jVbRef;
struct Q5f2jVbTarget {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual void *data(Q5f2jVbRef *r, u32 offset, u32 size);
    virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual int type(Q5f2jVbRef *r);
};
struct Q5f2jVbRef {
    Q5f2jVbTarget *target; u32 offset; u32 extra;
    bool invalid() const { return target == 0 || offset == 0xfffff; }
    int type() { return target->type(this); }
    void *data(u32 size) { return target->data(this, offset, size); }
};
struct Q5f2jVbSrc { virtual void init(); void *data; };
extern "C" {
Q5f2jVbRef *ts4_handle_forward_88150770(Q5f2jVbRef *out, void *handle, u32 *type_hash);
Q5f2jVbSrc *fn_881B4EF8(void);
Q5f2jVbSrc *fn_881B4E90(void);
Q5f2jVbSrc *fn_881B4E20(void);
Q5f2jVbSrc *fn_881B4DB8(void);

Q5f2jVbSrc *fn_887F9998(const Q5f2jVbKey *kind, Q5f2jVbHandle h, u32 *type)
{
    Q5f2jVbSrc *res = 0;
    Q5f2jVbRef r;
    void *p;
    ts4_handle_forward_88150770(&r, &h, type);
    u32 k = kind->v;
    if (r.invalid())
        return 0;
    switch (k) {
    case 0x6304551Fu:
        if (r.type() != 8) break;
        p = r.data(4);
        res = fn_881B4EF8();
        res->data = p;
        break;
    case 0x4538B1F4u:
        if (r.type() != 1) break;
        p = r.data(1);
        res = fn_881B4E90();
        res->data = p;
        break;
    case 0x95B29297u:
        if (r.type() != 2) break;
        p = r.data(4);
        res = fn_881B4EF8();
        res->data = p;
        break;
    case 0xE5791C94u:
        if (r.type() != 9) break;
        p = r.data(4);
        res = fn_881B4E20();
        res->data = p;
        break;
    case 0xCD0B222Fu:
        if (r.type() != 3) break;
        p = r.data(4);
        res = fn_881B4DB8();
        res->data = p;
        break;
    }
    if (res)
        res->init();
    return res;
}
}
