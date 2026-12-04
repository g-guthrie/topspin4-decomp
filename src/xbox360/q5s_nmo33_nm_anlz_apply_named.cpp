/* q5s nmo33 0x887EF498 (0x1b4, LTCG /Oc, no context): analyser call by name.
 * Clears the output text (fn_8816CAA0 with ""), then under the manager lock (+0x1c -> +0x8, vslots 1/2)
 * resolves the slot handle with fn_887EC1A8; in the entry's self-relative chunk list (+0x14, 8-byte
 * {rel, tag}, rel -1 = empty) finds the first chunk tagged 0x37662CB0 whose block key (+0xc) equals
 * block_key, then the block item (8 bytes {key, rel name}) whose key equals item_key, and calls the slot
 * object's target (slot->obj->in->target, vslot 25) with the item name text and the output text.
 * Returns that result, or 0 when nothing matched.
 * Codegen: begin/end as `r = 0; if (rel != -1) r = ...` (li + beq skip), the block key compared as
 * `block_key == b->key`, and the name select as `rel != -1 ? base + rel : ""` (add before the branch).
 */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
struct Q5sNmo33LsLock {
    virtual void v0();
    virtual void lock();
    virtual void unlock();
};
struct Q5sNmo33LsGuard {
    Q5sNmo33LsLock *l;
    __forceinline Q5sNmo33LsGuard(Q5sNmo33LsLock *x) : l(x) { l->lock(); }
    __forceinline ~Q5sNmo33LsGuard() { l->unlock(); }
};
struct Q5sNmo33LsLockHolder { char pad0[0x8]; Q5sNmo33LsLock lk; };
struct Q5sNmo33LsText { char *p; u32 n; u32 cap; };
extern "C" void ts4_assign_formatted_text(Q5sNmo33LsText *t, const char *s);
extern "C" void ts4_destroy_owned_object(void *p);
extern "C" void fn_8816CAA0(Q5sNmo33LsText *t, const char *s);
extern "C" const char lbl_880C1320[];
struct Q5sNmo33LsTarget {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual int apply(Q5sNmo33LsText *name, Q5sNmo33LsText *arg);
};
struct Q5sNmo33LsInner { char pad0[4]; Q5sNmo33LsTarget *target; };
struct Q5sNmo33LsObj { char pad0[0xc]; Q5sNmo33LsInner *in; };
struct Q5sNmo33LsSlot { u32 handle; u32 key; Q5sNmo33LsObj *obj; int pad[2]; };
struct Q5sNmo33LsSlots { char pad0[0x30]; Q5sNmo33LsSlot *slots; };
struct Q5sNmo33LsMgr { char pad0[0x1c]; Q5sNmo33LsLockHolder *locks; Q5sNmo33LsSlots *t; };
/* string field: self-relative offset, -1 = empty */
struct Q5sNmo33LsStr {
    int rel;
    __forceinline const char *get() { return rel != -1 ? (const char *)this + rel : lbl_880C1320; }
};
struct Q5sNmo33LsItem { u32 key; Q5sNmo33LsStr name; };
struct Q5sNmo33LsBlock {
    int rel; int count; char pad8[4]; u32 key;
    __forceinline Q5sNmo33LsItem *at(int i) { return (Q5sNmo33LsItem *)((char *)this + (i * 8 + rel)); }
};
struct Q5sNmo33LsChunk { int rel; u32 tag; };
struct Q5sNmo33LsChunks {
    int rel; int count;
    __forceinline Q5sNmo33LsChunk *begin() { Q5sNmo33LsChunk *r = 0; if (rel != -1) r = (Q5sNmo33LsChunk *)((char *)this + rel); return r; }
    __forceinline Q5sNmo33LsChunk *end() { Q5sNmo33LsChunk *r = 0; if (rel != -1) r = (Q5sNmo33LsChunk *)((char *)this + (count * 8 + rel)); return r; }
};
struct Q5sNmo33LsEntry { char pad0[0x14]; Q5sNmo33LsChunks chunks; };
struct Q5sNmo33LsRef { Q5sNmo33LsEntry *e; Q5sNmo33LsRef(Q5sNmo33LsEntry *x) : e(x) {} };
extern "C" Q5sNmo33LsRef fn_887EC1A8(Q5sNmo33LsMgr *m, u32 handle);

extern "C" int ts4_anlz_apply_named_887EF498(Q5sNmo33LsMgr *self, u32 handle, u32 block_key, u32 item_key, Q5sNmo33LsText *arg)
{
    int r = 0;
    fn_8816CAA0(arg, lbl_880C1320);
    Q5sNmo33LsGuard g(&self->locks->lk);
    Q5sNmo33LsRef ref = fn_887EC1A8(self, handle);
    if (ref.e) {
        Q5sNmo33LsChunk *p = ref.e->chunks.begin();
        Q5sNmo33LsChunk *e = ref.e->chunks.end();
        for (; p != e; p++) {
            if (p->tag == 0x37662CB0) {
                Q5sNmo33LsBlock *b = (Q5sNmo33LsBlock *)((char *)p + p->rel);
                if (block_key == b->key) {
                    int i;
                    for (i = 0; i < b->count; i++) {
                        Q5sNmo33LsItem *it = b->at(i);
                        if (it->key == item_key) {
                            Q5sNmo33LsText t;
                            ts4_assign_formatted_text(&t, it->name.get());
                            r = self->t->slots[handle & 0x3fff].obj->in->target->apply(&t, arg);
                            ts4_destroy_owned_object(t.p);
                            break;
                        }
                    }
                    break;
                }
            }
        }
    }
    return r;
}
