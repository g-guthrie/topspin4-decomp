/* nearmiss (nmo8 2026-12-02): 9 off on plain /Oc (same on LTCG /Oc, with or without pool primer, and as C++
 * with a destructor). Swing_DLL.xex 0x881D2D28 (0xC0): Lua binding. It copies script arg 0's string, calls
 * 0x881E7A80(lbl_88D41FC4, &str, 0 x6, (u8)0), releases the copy inline and returns 0.
 * The 9th argument is a byte in the stack parameter slot (stb r8,0x57(r1)). The same is seen at the 0x881E65A8
 * call site; with it declared, the frame and call sequence match.
 * Remaining blocker: register numbering in the inline release. The target loads s.p into r7 and uses r5 for
 * msr and r6 for the count; ours uses r5, r6, r7.
 * Tried: fam4_refstr.h ts4_str_release, inline helpers by char* and by Str*, a long result local, array and
 * word locals, a p local, a raw +0xc refs address, a recomputed rep (21-23 off), a volatile s.p read (10),
 * a copy+call+release helper, an int 9th arg (10), C++ ~Str. */
typedef unsigned int u32;
typedef unsigned char u8;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
typedef struct Q5sNmo8SqRep Q5sNmo8SqRep;
typedef struct Q5sNmo8SqOwn { void (**vt)(struct Q5sNmo8SqOwn *o, Q5sNmo8SqRep *r); } Q5sNmo8SqOwn;
struct Q5sNmo8SqRep { Q5sNmo8SqOwn *owner; int length; int capacity; volatile long refs; };
typedef struct Q5sNmo8SqStr { char *p; } Q5sNmo8SqStr;
typedef struct Q5sNmo8SqVal { u8 pad[0x10]; Q5sNmo8SqStr s; u8 pad2[0x24]; } Q5sNmo8SqVal;
typedef struct Q5sNmo8SqArgs { u8 reserved[0x380]; Q5sNmo8SqVal *items; u32 count; } Q5sNmo8SqArgs;
typedef struct Q5sNmo8SqCtx { u8 reserved[0x10]; Q5sNmo8SqArgs *args; } Q5sNmo8SqCtx;
typedef struct Q5sNmo8SqB1 { u8 v; } Q5sNmo8SqB1;
extern Q5sNmo8SqVal *g_ts4_default_script_value;
extern void *lbl_88D41FC4;
extern void fn_8818EB10(Q5sNmo8SqStr *out, const Q5sNmo8SqStr *src);
extern void fn_881E7A80(void *m, Q5sNmo8SqStr *s, u32 a, u32 b, u32 c, u32 d, u32 e, u32 f, u8 g);

int ts4_script_string_call_881E7A80_881D2D28(Q5sNmo8SqCtx *ctx)
{
    Q5sNmo8SqArgs *a = ctx->args;
    Q5sNmo8SqVal *v;
    Q5sNmo8SqStr s;
    Q5sNmo8SqRep *r;
    if (a->count > 0) v = a->items; else v = g_ts4_default_script_value;
    fn_8818EB10(&s, &v->s);
    fn_881E7A80(lbl_88D41FC4, &s, 0, 0, 0, 0, 0, 0, 0);
    r = (Q5sNmo8SqRep *)(s.p - 0x10);
    if (_InterlockedDecrement(&r->refs) == 0) r->owner->vt[2](r->owner, r);
    return 0;
}
