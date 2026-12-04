/* Swing_DLL.xex 0x887EA280: under the queue guard (+0x24 vtbl[1]/[2]), unless the queue is closed (+0x69) drop
 * any queued action with the same (kind, pad, key), stamp the key, push the action on the +0x48 vector and mark it
 * queued; returns 1 when added. LTCG: push_back callee as flags(/Ob1) context (act kept in r31 across it);
 * the remove call sits in a __forceinline helper taking the action (fixes the argument scheduling). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct NmoAq_Guard { void **vt; } NmoAq_Guard;
typedef struct NmoAq_Act { char pad[8]; u32 queued; char p1[4]; int pad_index; u32 kind; char p2[4]; u32 key; } NmoAq_Act;
typedef struct NmoAq_Queue { char pad[0x24]; NmoAq_Guard guard; char p1[0x48 - 0x28]; char acts[0x69 - 0x48]; u8 closed; } NmoAq_Queue;
extern u32 ts4_range_remove_887E98F0(NmoAq_Queue *q, u32 *kind, int pad, u32 key);
extern void ts4_u32_vec_push_back_881898E8(void *v, void *item);
#ifdef _MSC_VER
#define Q_INLINE __forceinline
#else
#define Q_INLINE static inline
#endif
Q_INLINE void nmoaq_remove(NmoAq_Queue *q, NmoAq_Act *a, u32 key)
{
    u32 kind = a->kind;
    ts4_range_remove_887E98F0(q, &kind, a->pad_index, key);
}
u8 ts4_action_queue_add_887EA280(NmoAq_Queue *q, NmoAq_Act *act, u32 key)
{
    NmoAq_Guard *g = &q->guard;
    u8 ok;
    ((void (*)(void *))g->vt[1])(g);
    ok = 0;
    if (!q->closed && act) {
        nmoaq_remove(q, act, key);
        act->key = key;
        ts4_u32_vec_push_back_881898E8(q->acts, &act);
        ok = 1;
        act->queued = 1;
    }
    ((void (*)(void *))g->vt[2])(g);
    return ok;
}
