/* Swing_DLL.xex 0x881BFE40 (size 0xf8): create a named child record and hang it
 * on parent->child (+0x08, counted pointer assigned with
 * ts4_assign_counted_8820AB10). The record comes from
 * ts4_guarded_pool_alloc_in_heap_881BD7A8 (null-checked as an operator new) and
 * is constructed in place: counted base {vtable lbl_880E74E4, refs 0}, owner
 * and parent 0, two empty ref-counted strings at +0x10 / +0x18 with a zero byte
 * at +0x14. Then name = the by-value string argument (assign 0x8819B0C8),
 * owner = a0 and parent = a1. The callee releases the by-value string at the
 * end (inlined interlocked decrement, allocator slot +0x8 frees at zero).
 * Matching notes: C++. Both constructors must be __forceinline. The vtable
 * store belongs to a base-class constructor; written in the derived body, it
 * is scheduled after the member strings (22 off).
 * Check: tools/fn_check_ltcg.py src/xbox360/q5s_nmo19_nm_named_child_create.cpp
 *        ts4_named_child_create_881BFE40=0x881BFE40 --flags /Oc
 */
#ifdef _MSC_VER
typedef unsigned int q5s_nmo19_nd_size;
#else
#define __forceinline inline
typedef __SIZE_TYPE__ q5s_nmo19_nd_size;
#endif
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
struct Q5sNmo19NdRep;
struct Q5sNmo19NdAlloc {
    virtual void slot0();
    virtual void slot1();
    virtual void Free(Q5sNmo19NdRep *rep);
};
struct Q5sNmo19NdRep {
    Q5sNmo19NdAlloc *alloc;
    u32 pad_04[2];
    volatile long refs;
    void Release() { if (_InterlockedDecrement(&refs) == 0) alloc->Free(this); }
};
struct Q5sNmo19NdMgr { virtual void f0(); virtual void f4(); virtual void f8(); virtual void fc(); virtual char *get(); };
extern "C" Q5sNmo19NdMgr *fn_881519D0(void);
struct Q5sNmo19NdStr;
extern "C" void ts4_if_call_seq_u32_off0_8819B0C8(Q5sNmo19NdStr *dst, const Q5sNmo19NdStr *src);
struct Q5sNmo19NdStr {
    char *p;
    Q5sNmo19NdStr() { p = fn_881519D0()->get() + 0x10; }
    Q5sNmo19NdStr(const Q5sNmo19NdStr &s);
    ~Q5sNmo19NdStr() { ((Q5sNmo19NdRep *)(p - 0x10))->Release(); }
    Q5sNmo19NdStr &operator=(const Q5sNmo19NdStr &s) { ts4_if_call_seq_u32_off0_8819B0C8(this, &s); return *this; }
};
extern "C" void *ts4_guarded_pool_alloc_in_heap_881BD7A8(void);
extern "C" const void *lbl_880E74E4[];
struct Q5sNmo19NdNode;
extern "C" Q5sNmo19NdNode **ts4_assign_counted_8820AB10(Q5sNmo19NdNode **self, Q5sNmo19NdNode *value);
struct Q5sNmo19NdParent { u32 f0, f4; Q5sNmo19NdNode *child; };
struct Q5sNmo19NdBase {
    const void *const *vt;   /* +0x00 */
    u32 refs;                /* +0x04 */
    __forceinline Q5sNmo19NdBase() : refs(0) { vt = lbl_880E74E4; }
};
struct Q5sNmo19NdNode : Q5sNmo19NdBase {
    u32 owner;               /* +0x08 */
    Q5sNmo19NdParent *parent;/* +0x0C */
    Q5sNmo19NdStr name;      /* +0x10 */
    u8 flag;                 /* +0x14 */
    Q5sNmo19NdStr s18;       /* +0x18 */
    __forceinline Q5sNmo19NdNode() : owner(0), parent(0), flag(0) {}
    static void *operator new(q5s_nmo19_nd_size) { return ts4_guarded_pool_alloc_in_heap_881BD7A8(); }
    static void operator delete(void *) {}
};
extern "C" void ts4_named_child_create_881BFE40(u32 owner, Q5sNmo19NdParent *parent, Q5sNmo19NdStr name)
{
    Q5sNmo19NdNode *n = new Q5sNmo19NdNode;
    n->name = name;
    n->owner = owner;
    n->parent = parent;
    ts4_assign_counted_8820AB10(&parent->child, n);
}
