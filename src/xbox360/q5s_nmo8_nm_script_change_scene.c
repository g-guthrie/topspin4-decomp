/* Swing_DLL.xex 0x887C26D0 (0xC4): Lua ChangeScene(name) (frontend-map section 2.1).
 * Copies argument 0 into a ref-counted string (fn_8818EB10), builds a text object from it and calls
 * fn_887BFDA8([0x88D45A60], &text, 0, 0, 0) to switch the RUI scene. Then it releases the string: an atomic
 * decrement of header+0xC at name-0x10, and at zero the allocator's vtable slot 2 frees it. The text object is
 * not freed here. Returns 0.
 * Match (nmo8 2026-12-02, plain /Oc): the string out-slot is `char *volatile` (lever AH). The original loads the
 * pointer straight into r31 and copies it to r4; a plain slot loads r4 and copies it to r31 (3 off).
 * Former draft: src/xbox360/drafts/pr2_script_entry_near.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8CsVal {
    int type;
    u32 reserved;
    union { int integer; double number; } value;
    u8 payload[0x28];
} Q5sNmo8CsVal;
typedef struct Q5sNmo8CsArgs { u8 reserved[0x380]; Q5sNmo8CsVal *items; u32 count; } Q5sNmo8CsArgs;
typedef struct Q5sNmo8CsCtx { u8 reserved[0x10]; Q5sNmo8CsArgs *args; } Q5sNmo8CsCtx;
typedef struct Q5sNmo8CsAlloc Q5sNmo8CsAlloc;
typedef struct Q5sNmo8CsAllocVt { void *f0; void *f4; void (*free)(Q5sNmo8CsAlloc *a, void *hdr); } Q5sNmo8CsAllocVt;
struct Q5sNmo8CsAlloc { Q5sNmo8CsAllocVt *vt; };
typedef struct Q5sNmo8CsHdr { Q5sNmo8CsAlloc *alloc; u32 f4; u32 f8; long refs; } Q5sNmo8CsHdr;
typedef struct Q5sNmo8CsText { char *p; u8 rest[8]; } Q5sNmo8CsText;
typedef struct Q5sNmo8CsRui Q5sNmo8CsRui;

extern Q5sNmo8CsVal *g_ts4_default_script_value;
extern Q5sNmo8CsRui *lbl_88D45A60;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern void fn_8818EB10(char *volatile *out, void *src);
extern void ts4_assign_formatted_text(Q5sNmo8CsText *dst, const char *text);
extern void fn_887BFDA8(Q5sNmo8CsRui *m, Q5sNmo8CsText *name, u32 a, u32 b, u32 c);

static Q5sNmo8CsVal *q5s_cs_arg_at(Q5sNmo8CsArgs *a, u32 i)
{
    if (a->count > i) {
        return &a->items[i];
    }
    return g_ts4_default_script_value;
}

u32 ts4_script_change_scene_887C26D0(Q5sNmo8CsCtx *c)
{
    char *volatile name;
    char *p;
    Q5sNmo8CsText s;
    Q5sNmo8CsHdr *h;
    fn_8818EB10(&name, q5s_cs_arg_at(c->args, 0)->payload);
    p = name;
    ts4_assign_formatted_text(&s, p);
    fn_887BFDA8(lbl_88D45A60, &s, 0, 0, 0);
    h = (Q5sNmo8CsHdr *)(p - 0x10);
    if (_InterlockedDecrement(&h->refs) == 0)
        h->alloc->vt->free(h->alloc, h);
    return 0;
}
