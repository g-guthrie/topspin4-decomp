/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): clear of a pooled list whose nodes hold a refcounted object
 * (eng subsystem, Q5S round 3). Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c.
 * Spec: work/specs/Q5S/q5s_eng_rcpool_clear.json.
 *
 * 0x881FBC60: pop every node (head +0x14, count +0x1C), drop its object reference (+0x8: atomic
 * decrement of refs +0x4, Destroy through vtable slot 2 at zero) and push the node on the free list
 * (+0x0); then reset head/tail and release the block list (+0x4) twice (the second call gets 0).
 * Codegen: the reference reset is a member of a pointer wrapper (`n->obj.Reset()`); dereferencing
 * `n->obj` directly lets MSVC drop the `if (n)` test of the free push. `head = head->next` as in
 * q5s_eng_pool_list_clear.c; the count re-read after the decrement gives the clrrwi copy.
 */
typedef unsigned int u32;
extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
struct Ts4RcObj {
    virtual void slot0();
    virtual void slot1();
    virtual void Destroy();
    volatile long refs;
    void Release() { if (_InterlockedDecrement(&refs) == 0) Destroy(); }
};
struct Ts4RcPtr { Ts4RcObj *p; void Reset() { if (p) { p->Release(); p = 0; } } };
struct Ts4RcNode { Ts4RcNode *next; u32 f4; Ts4RcPtr obj; };
extern "C" void ts4_node_list_run_8818A530(void *blocks);
struct Ts4RcPool {
    Ts4RcNode *free_head;
    void *blocks;
    u32 pad_08[3];
    Ts4RcNode *head;
    Ts4RcNode *tail;
    u32 count;
    void Free(Ts4RcNode *n) { if (n) { n->next = free_head; free_head = n; } }
    void ReleaseBlocks() { ts4_node_list_run_8818A530(blocks); blocks = 0; free_head = 0; }
};
/* Swing_DLL.xex 0x881FBC60 */
extern "C" void ts4_rcpool_clear_881FBC60(Ts4RcPool *p)
{
    while (p->count > 0) {
        Ts4RcNode *n = p->head;
        p->head = p->head->next;
        n->obj.Reset();
        p->Free(n);
        p->count--;
    }
    p->head = 0;
    p->tail = 0;
    p->ReleaseBlocks();
    p->ReleaseBlocks();
}
