// DRAFT (nmo34): 887EED70 Q5sNmo34LdSelf::load -- 6 instructions off (fn_check_ltcg, /Oc, b215).
// Check: DIFF=1 work/q5/tmp_nm/nmo34/chk2.sh <this> '?load@Q5sNmo34LdSelf@@UAAIPAUQ5sNmo34LdReq@@@Z=0x887EED70' --flags /Oc
// Remaining: (1) fn_8861A7C8 arg setup - target emits ori r4 before lwz r3,0x38/mr r6/li r5, ours ori last;
// (2) else (e->obj != 0) path: target lwz r3,0x58(r1) then li r26,0 and its beq goes to 887EEF14 (own tail),
//     ours li first and shares the tail.
// Tried (no better): return inside else, ret=0 before name(), else as fall-through, `return 0`, hash in a local,
//   notify in a local, swapped if/else (90 off).
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sNmo34LdLock { virtual void v0(); virtual void lock(); virtual void unlock(); };
struct Q5sNmo34LdOwner { char pad[8]; Q5sNmo34LdLock lock; };
struct Q5sNmo34LdStr { char *p; u32 a; };
extern "C" void ts4_pool_str8_ctor_8816D1A8(Q5sNmo34LdStr *s);
extern "C" void ts4_destroy_owned_object(void *p);
struct Q5sNmo34LdStrT : Q5sNmo34LdStr {
    __forceinline Q5sNmo34LdStrT() { ts4_pool_str8_ctor_8816D1A8(this); }
    __forceinline ~Q5sNmo34LdStrT() { ts4_destroy_owned_object(p); }
};
struct Q5sNmo34LdHnd;
struct Q5sNmo34LdMgr { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void release(Q5sNmo34LdHnd *h); };
struct Q5sNmo34LdRes { u32 a; Q5sNmo34LdMgr *mgr; };
struct Q5sNmo34LdHnd { Q5sNmo34LdRes *p; };
struct Q5sNmo34LdCont { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void init(Q5sNmo34LdRes *, u32, u32, u32, u32); };
struct Q5sNmo34LdObj {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual Q5sNmo34LdHnd open(Q5sNmo34LdStrT *s, u32 a, u32 b);
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void name(void *key, Q5sNmo34LdStrT *s);
};
struct Q5sNmo34LdEnt { u32 id; Q5sNmo34LdObj *obj; Q5sNmo34LdCont *cont; };
struct Q5sNmo34LdReq { u32 a0, a4; u32 arg; u32 ac; u32 key; };
extern "C" Q5sNmo34LdEnt *fn_887EA908(void *tbl, u32 key);
extern "C" void fn_887EA898(void *tbl, u32 key);
extern "C" Q5sNmo34LdCont *ts4_create_container_factory(void);
extern "C" void fn_8861A7C8(void *, u32, u32, Q5sNmo34LdObj *, u32);
extern "C" u32 lbl_88D48854;
struct Q5sNmo34LdSelf {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual u32 load(Q5sNmo34LdReq *r);
    virtual void v14(); virtual void v15();
    virtual Q5sNmo34LdObj *create(u32 id, u32 arg);
    char pad4[0x1c - 4];
    Q5sNmo34LdOwner *owner;
    void *tbl;
    char pad24[0x38 - 0x24];
    void *notify;
};

u32 Q5sNmo34LdSelf::load(Q5sNmo34LdReq *r)
{
    int ret = 4;
    Q5sNmo34LdLock *lk = &owner->lock;
    lk->lock();
    void *t = tbl;
    Q5sNmo34LdEnt *e = fn_887EA908(t, r->key);
    lk->unlock();
    if (e) {
        Q5sNmo34LdStrT s;
        if (!e->obj) {
            u32 id = e->id;
            Q5sNmo34LdObj *o = create(id, r->arg);
            if (o) {
                o->name(&lbl_88D48854, &s);
                Q5sNmo34LdHnd h = o->open(&s, 1, 0);
                if (h.p) {
                    Q5sNmo34LdCont *c = ts4_create_container_factory();
                    if (c) {
                        c->init(h.p, 0, 0, 0, 0);
                        e->cont = c;
                        e->obj = o;
                        fn_8861A7C8(notify, 0xDFA2AFF1, 0, o, 1);
                        ret = 0;
                    }
                    h.p->mgr->release(&h);
                }
            }
            if (ret != 0) {
                Q5sNmo34LdLock *lk2 = &owner->lock;
                lk2->lock();
                fn_887EA898(tbl, r->key);
                lk2->unlock();
            }
        } else {
            e->obj->name(&lbl_88D48854, &s);
            ret = 0;
        }
        return ret;
    }
    return 6;
}
