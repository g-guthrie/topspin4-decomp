/* Analyser framework (anlz): handle lookups and calls made under the manager's lock.
   The manager (lbl_88D45A04 singleton) holds at +0x1C an object whose sub-object at +0x8 is a lock with
   virtual lock() (slot 1) and unlock() (slot 2). Matched /Oc (plain route). */

struct AnlzLock {
    virtual void v0();
    virtual void lock();
    virtual void unlock();
};
/* RAII guard: the destructor's unlock() is what lets the early returns below schedule the vtable load before
   the result store. */
struct AnlzLockGuard {
    AnlzLock *l;
    AnlzLockGuard(AnlzLock *x) : l(x) { l->lock(); }
    ~AnlzLockGuard() { l->unlock(); }
};
struct AnlzLockHolder { char pad_0000[0x8]; AnlzLock lk; };
struct AnlzMgr { char pad_0000[0x1c]; AnlzLockHolder *locks; };

/* Entry of the slot object's 0x28-byte table (see fn_887EC1A8); the payload starts at +0xC. */
struct AnlzEntry { char pad_0000[0xc]; char payload[4]; };
/* One-word results returned by hidden pointer (classes with a constructor). */
struct AnlzEntryRef { AnlzEntry *e; AnlzEntryRef(AnlzEntry *x) : e(x) {} };
struct AnlzPayloadRef { void *p; AnlzPayloadRef(void *x) : p(x) {} };

extern "C" AnlzEntryRef fn_887EC1A8(AnlzMgr *m, unsigned handle);

/* 0x887ECC58: under the lock, resolve a slot handle to its table entry and return a pointer to the entry's
   payload (+0xC), or null when the handle does not resolve. */
extern "C" AnlzPayloadRef ts4_anlz_find_entry_payload_887ECC58(AnlzMgr *m, unsigned handle)
{
    AnlzLockGuard g(&m->locks->lk);
    AnlzEntryRef r = fn_887EC1A8(m, handle);
    if (r.e) return AnlzPayloadRef(r.e->payload);
    return AnlzPayloadRef(0);
}
