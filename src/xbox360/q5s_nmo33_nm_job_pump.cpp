/* q5s nmo33 0x887EA400 (0x150): under the lock at +0x24, retire or run the current job (+0x44): a job in
 * state 2 is run; otherwise the front pending entry is erased and the job is either pushed to the done list
 * (+0x54, calling finish() when in state 3) or deleted when its keep flag is set, and the slot is cleared.
 * With no current job and a non-empty pending list, the front job becomes current, enters state 2, is
 * started and the event at +0x64 is signalled.
 * LTCG route, /Oc, no context.
 * Codegen: C++ `delete self->cur` keeps the null test the C form folds away; `!empty()` plus `front()`
 * returning `*begin()` through an iterator object gives the `clrrwi r11,r11,0` copy before the load. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo33JqLock { virtual void v0(); virtual void lock(); virtual void unlock(); };
struct Q5sNmo33JqJob {
    virtual ~Q5sNmo33JqJob();
    virtual void v1();
    virtual void start();
    virtual void v3();
    virtual void finish();
    virtual void v5();
    virtual void run();
    u32 pad4;
    int state;
    u8 keep;
};
struct Q5sNmo33JqIt { Q5sNmo33JqJob **p; __forceinline Q5sNmo33JqIt(Q5sNmo33JqJob **q) : p(q) {} __forceinline Q5sNmo33JqJob *&operator*() const { return *p; } };
struct Q5sNmo33JqVec {
    Q5sNmo33JqJob **b, **e, **c;
    __forceinline Q5sNmo33JqIt begin() { return Q5sNmo33JqIt(b); }
    __forceinline bool empty() const { return b == e; }
    __forceinline Q5sNmo33JqJob *&front() { return *begin(); }
};
struct Q5sNmo33JqSelf {
    char pad[0x24];
    Q5sNmo33JqLock lock;    /* +0x24 */
    char p28[0x1c];
    Q5sNmo33JqJob *cur;     /* +0x44 */
    Q5sNmo33JqVec pending;  /* +0x48 */
    Q5sNmo33JqVec done;     /* +0x54 */
    char p60[4];
    u32 event;              /* +0x64 */
};
extern "C" void ts4_vec_erase_one_881AAE10(Q5sNmo33JqVec *v, Q5sNmo33JqJob **at);
extern "C" void ts4_u32_vec_push_back_881898E8(Q5sNmo33JqVec *v, Q5sNmo33JqJob **val);
extern "C" void ts4_if_call_seq_NtSetEvent_8857C1F8(u32 h);

extern "C" void ts4_job_queue_pump_887EA400(Q5sNmo33JqSelf *self)
{
    Q5sNmo33JqLock *lk = &self->lock;
    lk->lock();
    Q5sNmo33JqJob *cur = self->cur;
    if (cur) {
        if (cur->state != 2) {
            ts4_vec_erase_one_881AAE10(&self->pending, self->pending.b);
            if (!self->cur->keep) {
                Q5sNmo33JqJob *t = self->cur;
                ts4_u32_vec_push_back_881898E8(&self->done, &t);
                if (self->cur->state == 3)
                    self->cur->finish();
            } else {
                delete self->cur;
            }
            self->cur = 0;
        } else {
            cur->run();
        }
    }
    if (self->cur == 0 && !self->pending.empty()) {
        self->cur = self->pending.front();
        self->cur->state = 2;
        self->cur->start();
        ts4_if_call_seq_NtSetEvent_8857C1F8(self->event);
    }
    lk->unlock();
}
