/* 0x881BD828: return a node to the free-list pool lbl_88C6C28C under the
 * per-thread heap-scope guard (heap lbl_88D41FC0). fb_dtor_wrapper.c and
 * fb_dtor_vtable_only.c call it as fn_881BD828, so the name is kept.
 * Lever: the guard ctor tests the stored member (heap), not the parameter.
 * LTCG, /Oc, context as in the spec (thread-slot helpers kept out of line). */
typedef unsigned char u8;
typedef unsigned int u32;
#ifdef _MSC_VER
typedef u32 q5s_nmo22_gp_uptr;
#else
typedef unsigned long q5s_nmo22_gp_uptr;
#endif

struct Q5sNmo22GpHeap { u8 pad[0x6c]; u32 slot_off; };
struct Q5sNmo22GpGuard;

extern "C" {
extern void *lbl_88D459B4;                 /* thread-slot key */
extern Q5sNmo22GpHeap *lbl_88D41FC0;        /* current heap */
struct Q5sNmo22GpNode { Q5sNmo22GpNode *next; };
struct Q5sNmo22GpPool { Q5sNmo22GpNode *head; };
extern Q5sNmo22GpPool lbl_88C6C28C;
u8 *ts4_input_thread_slot_data_88883CD0(void *key);
void ts4_guard_dtor_881E3988(Q5sNmo22GpGuard *self);
}

struct Q5sNmo22GpGuard {
    Q5sNmo22GpHeap *heap;
    u8 saved;
    Q5sNmo22GpGuard(Q5sNmo22GpHeap *h)
    {
        heap = h;
        saved = 0;
        if (heap != 0) {
            void *key = lbl_88D459B4;
            saved = 0;
            u8 *base = ts4_input_thread_slot_data_88883CD0(key) + 0x18;
            u8 *rec = heap->slot_off + base;
            rec[1] = 0;
        }
    }
    ~Q5sNmo22GpGuard() { ts4_guard_dtor_881E3988(this); }
};


static inline void q5s_nmo22_gp_free(Q5sNmo22GpPool *pool, void *p)
{
    if (p) {
        Q5sNmo22GpNode *n = (Q5sNmo22GpNode *)p;
        n->next = pool->head;
        pool->head = n;
    }
}
/* 0x881BD828 */
extern "C" void fn_881BD828(void *p)
{
    Q5sNmo22GpGuard g(lbl_88D41FC0);
    q5s_nmo22_gp_free(&lbl_88C6C28C, p);
}
