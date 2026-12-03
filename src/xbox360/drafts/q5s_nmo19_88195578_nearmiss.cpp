/* nearmiss: 130 off (size 0x2bc vs 0x2dc); blocker: the target keeps unsimplified subic/subfe/clrlwi/cmplwi bools on the
 * drive-list loop tests (first-loop entry and back edge, second-loop entry), the open pattern of 881FB550 / 8863F8D0.
 * Without them the compiler hoists the path-length address (extra saved reg, __savegprlr_24 vs _25).
 * Already matching: prologue to the ctor (base class Q5sNmo19FoBase(owner) with the vtable store), string temp,
 * replace('/', '\\'), the singleton, placement-new on the pool 0x8818A3E0, the inlined slot restore at the end.
 * Tried for the bool (all fold to cmplwi): forceinline valid() returning bool / u8 local; non-inline member;
 * extern context function p != 0 and ne(p, 0) (LTCG-inlined, still folded); first()/next() bool locals;
 * iterator operator!= against a temporary It(0); (u8) casts, == true, !=0 on u8.
 * Check: tools/fn_check_ltcg.py <this> ts4_file_open_88195578=0x88195578 --flags /Oc
 * (nmo19 2026-12-03) */
typedef unsigned int q5s_nmo19_fo_size;
#else
#define __forceinline inline
typedef __SIZE_TYPE__ q5s_nmo19_fo_size;
#endif
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
struct Q5sNmo19FoRep;
struct Q5sNmo19FoAlloc {
    virtual void slot0();
    virtual void slot1();
    virtual void Free(Q5sNmo19FoRep *rep);
};
struct Q5sNmo19FoRep {
    Q5sNmo19FoAlloc *alloc;
    int len;
    u32 pad_08;
    volatile long refs;
    void Release() { if (_InterlockedDecrement(&refs) == 0) alloc->Free(this); }
};
struct Q5sNmo19FoMgr { virtual void f0(); virtual void f4(); virtual void f8(); virtual void fc(); virtual char *get(); };
extern "C" Q5sNmo19FoMgr *fn_881519D0(void);
struct Q5sNmo19FoStr;
extern "C" void ts4_if_call_seq_u32_off0_8819B0C8(Q5sNmo19FoStr *dst, const Q5sNmo19FoStr *src);
extern "C" void *ts4_assign_text_from_c_string(void *destination, const char *source);
extern "C" void fn_8819B818(Q5sNmo19FoStr *s, int from, int to);
struct Q5sNmo19FoStr {
    char *p;
    Q5sNmo19FoStr() { p = fn_881519D0()->get() + 0x10; }
    Q5sNmo19FoStr(const char *s) { ts4_assign_text_from_c_string(this, s); }
    ~Q5sNmo19FoStr() { ((Q5sNmo19FoRep *)(p - 0x10))->Release(); }
    Q5sNmo19FoStr &operator=(const Q5sNmo19FoStr &s) { ts4_if_call_seq_u32_off0_8819B0C8(this, &s); return *this; }
    int len() const { return ((Q5sNmo19FoRep *)(p - 0x10))->len; }
};
extern "C" u32 ts4_thread_slot_word_exchange_88198CE0(u32 v);
extern "C" u32 *ts4_input_thread_slot_data_88883CD0(u32 off);
extern "C" u32 lbl_88D459B4;
extern "C" u32 lbl_88D3E3A4;
extern "C" int ts4_ascii_lower_to_upper_88564790(int c);
struct Q5sNmo19FoPool;
extern "C" void *fn_8818A3E0(Q5sNmo19FoPool *pool);
struct Q5sNmo19FoSys { u32 f0; char *f4; };
extern "C" Q5sNmo19FoSys *lbl_88D3E3A8;
extern "C" void fn_88195368(void);
extern "C" const void *lbl_880DD440[];
struct Q5sNmo19FoDrive { u32 mask; };
struct Q5sNmo19FoLink { Q5sNmo19FoLink *next; u32 f4; Q5sNmo19FoDrive *drive; };
struct Q5sNmo19FoOwner { u32 f0; char *f4; };
struct Q5sNmo19FoIt {
    Q5sNmo19FoLink *p;
    __forceinline bool valid() const { return p != 0; }
};
struct Q5sNmo19FoBase {
    const void *const *vt;   /* +0x00 */
    u32 refs;                /* +0x04 */
    Q5sNmo19FoOwner *owner;  /* +0x08 */
    __forceinline Q5sNmo19FoBase(Q5sNmo19FoOwner *o) : refs(0), owner(o) { vt = lbl_880DD440; }
};
struct Q5sNmo19FoFile : Q5sNmo19FoBase {
    u32 fc;                  /* +0x0C */
    u32 f10;                 /* +0x10 */
    Q5sNmo19FoStr path;      /* +0x14 */
    u32 f18;
    Q5sNmo19FoDrive *drive;  /* +0x1C */
    u32 f20, f24, f28;
    int f2c;
    u32 f30;
    int f34;
    __forceinline Q5sNmo19FoFile(Q5sNmo19FoOwner *o) : Q5sNmo19FoBase(o), f10(0), f18(0), drive(0), f20(0), f24(0), f28(0), f2c(-1), f30(0), f34(-1) {}
    static void *operator new(q5s_nmo19_fo_size, Q5sNmo19FoPool *pool) { return fn_8818A3E0(pool); }
    static void operator delete(void *, Q5sNmo19FoPool *) {}
};
extern "C" Q5sNmo19FoFile **ts4_assign_counted_8820AB10(Q5sNmo19FoFile **self, Q5sNmo19FoFile *value);

static __forceinline u32 *slot_word(void) { return ts4_input_thread_slot_data_88883CD0(lbl_88D459B4); }
static __forceinline void slot_restore(u32 v)
{
    u32 *p = slot_word();
    if (v == 0) {
        v = *slot_word();
        if (v == 0)
            v = (u32)-1;
    }
    *p = v;
}

extern "C" void ts4_file_open_88195578(Q5sNmo19FoOwner *owner, Q5sNmo19FoFile **out, const char *name)
{
    u32 old = ts4_thread_slot_word_exchange_88198CE0(lbl_88D3E3A4);
    {
        Q5sNmo19FoStr path;
        path = Q5sNmo19FoStr(name);
        fn_8819B818(&path, '/', '\\');
        if (lbl_88D3E3A8 == 0)
            fn_88195368();
        ts4_assign_counted_8820AB10(out, new ((Q5sNmo19FoPool *)(lbl_88D3E3A8->f4 + 0x7c)) Q5sNmo19FoFile(owner));
        (*out)->fc = 0;
        (*out)->path = path;
        Q5sNmo19FoIt it;
        const char *s = path.p;
        for (it.p = *(Q5sNmo19FoLink **)(owner->f4 + 0xc8); it.valid(); it.p = it.p->next) {
            Q5sNmo19FoDrive *d = it.p->drive;
            int idx = 0x1f;
            if (((Q5sNmo19FoRep *)(s - 0x10))->len > 0 && s[1] == ':')
                idx = ts4_ascii_lower_to_upper_88564790(s[0]) - 'A';
            if ((1 << idx) & d->mask) {
                (*out)->drive = d;
                break;
            }
        }
        if ((*out)->drive == 0) {
            for (it.p = *(Q5sNmo19FoLink **)(owner->f4 + 0xc8); it.valid(); it.p = it.p->next) {
                if (it.p->drive->mask & 0x80000000) {
                    (*out)->drive = it.p->drive;
                    break;
                }
            }
        }
    }
    slot_restore(old);
}
