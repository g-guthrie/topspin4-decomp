/* Swing_DLL.xex 0x887EF650 (0x170, LTCG /Oc, no context): analyser call by key, sibling of ts4_anlz_apply_named_887EF498. Clears the output text, then under the manager lock resolves the slot handle with fn_887EC1A8; in the entry's self-relative chunk list finds the first chunk tagged 0x9FA1B35D whose record key (+0) equals key, and calls the slot object's target (vslot 25) with the record's name text (self-relative at +4, -1 = empty) and the output text. Returns that result, or 0. Same levers as the sibling: guard object for the lock, begin/end as r = 0 then the conditional add, and the key compared as key == b->key. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Q5sNmo34AgLock {
    virtual void v0();
    virtual void lock();
    virtual void unlock();
};
struct Q5sNmo34AgGuard {
    Q5sNmo34AgLock *l;
    __forceinline Q5sNmo34AgGuard(Q5sNmo34AgLock *x) : l(x) { l->lock(); }
    __forceinline ~Q5sNmo34AgGuard() { l->unlock(); }
};
struct Q5sNmo34AgLockHolder { char pad0[0x8]; Q5sNmo34AgLock lk; };
struct Q5sNmo34AgText { char *p; u32 n; u32 cap; };
extern "C" void ts4_assign_formatted_text(Q5sNmo34AgText *t, const char *s);
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void fn_8816CAA0(Q5sNmo34AgText *t, const char *s);
extern "C" const char lbl_880C1320[];
struct Q5sNmo34AgTarget {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual int apply(Q5sNmo34AgText *name, Q5sNmo34AgText *arg);
};
struct Q5sNmo34AgInner { char pad0[4]; Q5sNmo34AgTarget *target; };
struct Q5sNmo34AgObj { char pad0[0xc]; Q5sNmo34AgInner *in; };
struct Q5sNmo34AgSlot { u32 handle; u32 key; Q5sNmo34AgObj *obj; int pad[2]; };
struct Q5sNmo34AgSlots { char pad0[0x30]; Q5sNmo34AgSlot *slots; };
struct Q5sNmo34AgMgr { char pad0[0x1c]; Q5sNmo34AgLockHolder *locks; Q5sNmo34AgSlots *t; };
/* string field: self-relative offset, -1 = empty */
struct Q5sNmo34AgStr {
    int rel;
    __forceinline const char *get() { return rel != -1 ? (const char *)this + rel : lbl_880C1320; }
};
struct Q5sNmo34AgChunk { int rel; u32 tag; };
struct Q5sNmo34AgChunks {
    int rel; int count;
    __forceinline Q5sNmo34AgChunk *begin() { Q5sNmo34AgChunk *r = 0; if (rel != -1) r = (Q5sNmo34AgChunk *)((char *)this + rel); return r; }
    __forceinline Q5sNmo34AgChunk *end() { Q5sNmo34AgChunk *r = 0; if (rel != -1) r = (Q5sNmo34AgChunk *)((char *)this + (count * 8 + rel)); return r; }
};
struct Q5sNmo34AgEntry { char pad0[0x14]; Q5sNmo34AgChunks chunks; };
struct Q5sNmo34AgRef { Q5sNmo34AgEntry *e; Q5sNmo34AgRef(Q5sNmo34AgEntry *x) : e(x) {} };
extern "C" Q5sNmo34AgRef fn_887EC1A8(Q5sNmo34AgMgr *m, u32 handle);

struct Q5sNmo34AgKeyed { u32 key; Q5sNmo34AgStr name; };

extern "C" int ts4_anlz_apply_keyed_887EF650(Q5sNmo34AgMgr *self, u32 handle, u32 key, Q5sNmo34AgText *arg)
{
    int r = 0;
    fn_8816CAA0(arg, lbl_880C1320);
    Q5sNmo34AgGuard g(&self->locks->lk);
    Q5sNmo34AgRef ref = fn_887EC1A8(self, handle);
    if (ref.e) {
        Q5sNmo34AgChunk *p = ref.e->chunks.begin();
        Q5sNmo34AgChunk *e = ref.e->chunks.end();
        for (; p != e; p++) {
            if (p->tag == 0x9FA1B35D) {
                Q5sNmo34AgKeyed *b = (Q5sNmo34AgKeyed *)((char *)p + p->rel);
                if (key == b->key) {
                    Q5sNmo34AgText t;
                    ts4_assign_formatted_text(&t, b->name.get());
                    r = self->t->slots[handle & 0x3fff].obj->in->target->apply(&t, arg);
                    ts4_destroy_owned_object(t.p);
                    break;
                }
            }
        }
    }
    return r;
}
