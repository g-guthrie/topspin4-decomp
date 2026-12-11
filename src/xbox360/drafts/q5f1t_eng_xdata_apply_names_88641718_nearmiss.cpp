/* nearmiss: 16 off (perm best 16, 103 targeted + 156 untargeted candidates); one register pair swapped: the game
 * keeps the zero constant in r27 and the copied vector's first pointer in r26, this source the other way round.
 * No instruction differs otherwise. Tried: first = 0 before the test / ?: / inline allocator helper, an inline
 * ucopy returning the end, the copy held in a local {first,last} struct, a named zero local, declaration and
 * statement orders, 1-8 dead pad locals, `if (first)` forms.
 * Levers that worked: both 0x200 buffers declared at function scope (else they share one slot and the two
 * loops merge), __forceinline on the handle null test and on the two loops, flags(/Ob1) on q5s_cont_misc.cpp
 * and cx26_core_b.c.
 * Check: fn_check_ltcg --flags /Oc --auto-context (12 contexts, all callees matched except ts4_memset). */
/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): apply the XData mode to every name of the global name list
 * (eng subsystem, Q5 run F1t). Route: LTCG (/Oc). Spec: work/specs/Q5K/q5f1t_eng_xdata_apply_names.json.
 */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif

extern "C" long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

struct EngXStore;
struct EngXH { EngXStore *o; u32 id; u32 x8; };

struct Ts4StrRep;
struct Ts4StrAllocator {
    virtual void slot0();
    virtual void slot1();
    virtual void Free(Ts4StrRep *rep);           /* +0x8 */
};
struct Ts4StrRep {
    Ts4StrAllocator *alloc;                      /* +0x0 */
    u32 pad_04[2];
    volatile long refs;                          /* +0xC */
    void Release()
    {
        if (_InterlockedDecrement(&refs) == 0)
            alloc->Free(this);
    }
};

struct EngStr { char *data; };
struct EngStrVec { EngStr *first; EngStr *last; };
struct EngNameOwner { char pad_00[0xF8]; EngStrVec names; };

extern "C" EngNameOwner *lbl_88D41FC4;
extern "C" unsigned char lbl_88C4589D;
extern "C" const char lbl_880F60F0[];

extern "C" EngStr *ts4_if_call_seq_u32_lbl_88D45B38_88162340(void *alloc, u32 n);
extern "C" int fn_881519D0(void);
extern "C" void ts4_string_copy_mgr_8819AFC8(void *dst, void *src, int mgr);
extern "C" void *ts4_memset(void *dst, int c, u32 n);
extern "C" int ts4_format_text(char *dst, u32 size, const char *fmt, ...);
extern "C" void ts4_if_set_u32_off0_8862C0E8(EngXH *out, const char *path);
extern "C" void ts4_xdata_set_mode_8863B290(EngXH h);
extern "C" void ts4_xdata_reset_8863B178(EngXH h);
extern "C" void ts4_destroy_owned_object(void *p);

static __forceinline bool eng_xh_null(const EngXH *h) { return h->o == 0 || h->id == 0xfffff; }

static inline void eng_str_copy(EngStr *dst, EngStr *src)
{
    int mgr = ((int *)src->data)[-4];
    ts4_string_copy_mgr_8819AFC8(dst, src, mgr != 0 ? mgr : fn_881519D0());
}

static __forceinline void eng_names_set_mode(EngXH *h, EngStr *first, EngStr *last, char *buf)
{
    EngStr *p;
    for (p = first; last != p; ++p) {
        ts4_memset(buf, 0, 0x200);
        ts4_format_text(buf, 0x200, lbl_880F60F0, p->data);
        ts4_if_set_u32_off0_8862C0E8(h, buf);
        if (!eng_xh_null(h))
            ts4_xdata_set_mode_8863B290(*h);
    }
}

static __forceinline void eng_names_reset(EngXH *h, EngStr *first, EngStr *last, char *buf)
{
    EngStr *p;
    for (p = first; last != p; ++p) {
        ts4_memset(buf, 0, 0x200);
        ts4_format_text(buf, 0x200, lbl_880F60F0, p->data);
        ts4_if_set_u32_off0_8862C0E8(h, buf);
        if (!eng_xh_null(h))
            ts4_xdata_reset_8863B178(*h);
    }
}

/* Swing_DLL.xex 0x88641718: set the "names applied" flag, copy the owner's name list (+0xF8), format each
 * name into a path, resolve it to a handle and set (flag on) or reset (flag off) its XData mode, then
 * release the copied names. */
extern "C" void ts4_xdata_apply_name_list_88641718(void)
{
    EngXH h;
    EngStrVec *src;
    EngStr *first, *last, *p, *q, *e;
    u32 n;
    char set_buf[0x200];
    char reset_buf[0x200];

    h.o = 0;
    h.id = 0;
    src = &lbl_88D41FC4->names;
    lbl_88C4589D = 1;
    h.x8 = 0;
    n = (u32)(src->last - src->first);
    if (n != 0)
        first = ts4_if_call_seq_u32_lbl_88D45B38_88162340(&h.x8, n);
    else
        first = 0;
    e = src->last;
    last = first;
    for (q = src->first; q != e; ++q, ++last) {
        if (last != 0)
            eng_str_copy(last, q);
    }
    if (lbl_88C4589D)
        eng_names_set_mode(&h, first, last, set_buf);
    else
        eng_names_reset(&h, first, last, reset_buf);
    for (p = first; p != last; ++p)
        ((Ts4StrRep *)(p->data - 0x10))->Release();
    if (first != 0)
        ts4_destroy_owned_object(first);
}
