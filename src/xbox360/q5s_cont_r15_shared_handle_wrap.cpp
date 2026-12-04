/* Create a shared handle for a key; when its probe reports empty, wrap it in a tracked 0x24-byte object and drop
 * the local reference (cont, r15). 0x88189B60 is slot 3 of the table at 0x880DCEE8; the owner pointer is unused.
 * The handle class (vtable 0x880DCE3C, ctor 0x888907A0) is the one of q5s_world_shared_handle.cpp; the base is
 * redeclared here under a private name (Q5sContWrapBase88089574, +0x04 shared flag, +0x06 refcount). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef unsigned int Q5sContWrapSize;
#else
typedef __SIZE_TYPE__ Q5sContWrapSize;
#endif

struct Q5sContWrapHdr { u32 w0; u16 size; };
extern "C" {
extern u32 lbl_88CACF08;
void *KeTlsGetValue(u32 index);
Q5sContWrapHdr *fn_8841A510(void *allocator, int size, int kind);
}

/* Tracked allocation: TLS allocator, kind 0x1A, the size kept at +4 of the header. The named allocator local puts
 * `li r5,0x1a` before `li r4,size` (a nested call argument gives the reverse). */
inline void *Q5sContWrapAlloc(int n)
{
    void *a = KeTlsGetValue(lbl_88CACF08);
    Q5sContWrapHdr *h = fn_8841A510(a, n, 0x1a);
    h->size = (u16)n;
    return h;
}

struct Q5sContWrapProbe { u8 flag; };

struct Q5sContWrapBase88089574 {
    u16 shared;                                  /* +0x04 */
    short refs;                                  /* +0x06 */
    virtual void destroy(int flags);
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual Q5sContWrapProbe probe();            /* slot 6 (+0x18) V 88189B60 */
};

struct Ts4SharedHandle880DCE3C : Q5sContWrapBase88089574 {
    u32 handle;
    u8 active;
    Ts4SharedHandle880DCE3C(u32 a);
    void *operator new(Q5sContWrapSize n) { return Q5sContWrapAlloc((int)n); }
    void operator delete(void *) {}
};

extern "C" void *ts4_if_call_seq_u32_off8_8841B2F0(void *mem, Q5sContWrapBase88089574 *obj, int flags);


/* Swing_DLL.xex 0x88189B60 */
extern "C" void *ts4_shared_handle_make_wrapped_88189B60(void *owner, u32 key)
{
    Ts4SharedHandle880DCE3C *obj = new Ts4SharedHandle880DCE3C(key);
    if (obj->probe().flag == 0) {
        void *res = ts4_if_call_seq_u32_off8_8841B2F0(Q5sContWrapAlloc(0x24), obj, 0x1000);
        if (obj->shared != 0) {
            if (--obj->refs == 0)
                obj->destroy(1);
        }
        return res;
    }
    return obj;
}
