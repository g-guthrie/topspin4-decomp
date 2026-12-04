/* q5s nmo33 0x887ECF20 (0x10c, LTCG /Oc, no context): lock the hub (+0x1c, lock object at +8, vslot 1); if
 * the hub's job list (+0x28, circular, sentinel head) is non-empty and its first item is not busy (+0x18),
 * start it with fn_887ECE50(self, item); then prune the queue (+0x20) vector at +0x20/+0x24: each item with
 * live (+0xc) == 0 goes to ts4_if_get_u32_off0_887EB5F8(self, item) and is erased by memmove (fn_88562DC0);
 * finally call the queue's vslot 2 and unlock (vslot 2).
 * Codegen: the empty-list test compares the pointers as signed longs (cmpw); a `q` local reassigned in the
 * do-while condition lets the post-loop vcall reuse r3 (otherwise it reloads self->queue, 18 off). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo33JuLock Q5sNmo33JuLock;
typedef struct Q5sNmo33JuLockVt { void *s0; void (*lock)(Q5sNmo33JuLock *self); void (*unlock)(Q5sNmo33JuLock *self); } Q5sNmo33JuLockVt;
struct Q5sNmo33JuLock { Q5sNmo33JuLockVt *vt; };
typedef struct Q5sNmo33JuItem { char pad[0xc]; int live; char pad10[8]; u8 busy; } Q5sNmo33JuItem;
typedef struct Q5sNmo33JuNode { struct Q5sNmo33JuNode *next; void *prev; Q5sNmo33JuItem *item; } Q5sNmo33JuNode;
typedef struct Q5sNmo33JuHub { char pad[8]; Q5sNmo33JuLock lock; char padc[0x1c]; Q5sNmo33JuNode *head; } Q5sNmo33JuHub;
typedef struct Q5sNmo33JuQueue Q5sNmo33JuQueue;
typedef struct Q5sNmo33JuQueueVt { void *s0, *s1; void (*done)(Q5sNmo33JuQueue *self); } Q5sNmo33JuQueueVt;
struct Q5sNmo33JuQueue { Q5sNmo33JuQueueVt *vt; char pad4[0x1c]; Q5sNmo33JuItem **begin, **end; };
typedef struct Q5sNmo33JuSelf { char pad[0x1c]; Q5sNmo33JuHub *hub; Q5sNmo33JuQueue *queue; } Q5sNmo33JuSelf;
extern void fn_887ECE50(Q5sNmo33JuSelf *self, Q5sNmo33JuItem *it);
extern void ts4_if_get_u32_off0_887EB5F8(Q5sNmo33JuSelf *self, Q5sNmo33JuItem *it);
extern void *fn_88562DC0(void *dst, const void *src, unsigned int n);
void ts4_jobs_update_887ECF20(Q5sNmo33JuSelf *self)
{
    Q5sNmo33JuLock *lk = &self->hub->lock;
    Q5sNmo33JuItem **p, **n;
    Q5sNmo33JuQueue *q;
    lk->vt->lock(lk);
    if ((long)self->hub->head->next != (long)self->hub->head && !self->hub->head->next->item->busy)
        fn_887ECE50(self, self->hub->head->next->item);
    q = self->queue;
    p = q->begin;
    if (p != q->end) {
        n = p + 1;
        do {
            if ((*p)->live == 0) {
                Q5sNmo33JuItem ***v;
                ts4_if_get_u32_off0_887EB5F8(self, *p);
                v = &self->queue->begin;
                if (n != v[1]) fn_88562DC0(p, n, (char *)v[1] - (char *)n);
                v[1]--;
            } else { n++; p++; }
        } while (p != (q = self->queue)->end);
    }
    q->vt->done(q);
    lk->vt->unlock(lk);
}
