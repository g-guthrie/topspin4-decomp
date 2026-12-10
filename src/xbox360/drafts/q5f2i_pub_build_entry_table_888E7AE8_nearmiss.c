/* nearmiss: 10 off (perm best 11), plain route; fn_888E7AE8 (pub, build entry table).
 * Remaining: (1) the count load uses r10 here vs r11 in the original; (2) loop guard order is
 * cmplwi/stw/beq/lwz obj in the original (an `if (n != 0)` wrapper fixes the order but changes the
 * register allocation); (3) one add operand order in the self-relative accesses (numbering dependent,
 * period-8 pads).
 * The two adjacent globals are addressed from one anchor with a -4 offset; only the G macro
 * (`(Globals *)((char *)&lbl - 4)`) reproduces that. Per-statement block-local temps matter.
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned short u16;
typedef struct Src { int name; u32 p4[2]; int fc; u32 p10[2]; int f18; u32 p1c[2]; int f24; u32 p28[2]; int f30; u32 p34[2]; u32 f3c; u16 f40; u16 f42; } Src;
typedef struct Arr { int rel; int count; } Arr;
typedef struct Obj { char p0[0x54]; Arr *arr; } Obj;
typedef struct Entry { void *name; u32 f4; void *f8; void *fc; void *f10; void *f14; u32 f18; u32 f1c; } Entry;
extern void *lbl_88D45B38;
typedef struct Globals { Obj *obj; Entry *tab; } Globals;
extern Entry *lbl_88D4590C;
#define G ((Globals *)((char *)&lbl_88D4590C - 4))
void *fn_88613268(void *heap, int size, int align, int flags, int tag);
void *fn_8892AFF0(void *p);
void fn_888CE028(void);
void fn_888E7AE8(void);
static __forceinline void entry_ctor(Entry *e)
{
    e->name = 0;
    e->f8 = 0;
    e->f14 = 0;
    e->f10 = 0;
    e->fc = 0;
    e->f18 = 0;
    e->f1c = 0;
}
static __forceinline Entry *new_entries(int n)
{
    Entry *p = (Entry *)fn_88613268(lbl_88D45B38, n * sizeof(Entry), 4, 0, 2);
    if (p) {
        Entry *e = p;
        int i;
        for (i = n - 1; i >= 0; --i) {
            entry_ctor(e);
            ++e;
        }
        return p;
    }
    return 0;
}
static __forceinline Obj *new_obj(void)
{
    void *mem = fn_88613268(lbl_88D45B38, 0x58, 4, 0, 2);
    if (mem) {
        fn_8892AFF0(mem);
        return (Obj *)mem;
    }
    return 0;
}
static __forceinline void *rel(int *r)
{
    return (char *)r + *r;
}
static __forceinline Src *at(Arr *a, int i)
{
    return (Src *)((char *)a + a->rel) + i;
}
void fn_888E7AE8(void)
{
    u32 n, i; int pad0 = 0, pad1 = 0, pad2 = 0;
    Entry *tab;
    Obj *obj;
    G->obj = new_obj();
    fn_888CE028();
    n = G->obj->arr->count;
    tab = new_entries(n);
    G->tab = tab;
    obj = G->obj;
    for (i = 0; i < n; ++i) {
        tab[i].name = rel(&at(obj->arr, i)->name);
        { Entry *e = &tab[i]; e->f8 = rel(&at(obj->arr, i)->f24); }
        { Arr *a = obj->arr; tab[i].fc = rel(&at(a, i)->f30); }
        { Src *s = at(obj->arr, i); tab[i].f10 = rel(&s->fc); }
        { Arr *a = obj->arr; tab[i].f14 = rel(&at(a, i)->f18); }
        tab[i].f18 = at(obj->arr, i)->f40;
        { Src *s = at(obj->arr, i); tab[i].f1c = s->f42; }
        tab[i].f4 = at(obj->arr, i)->f3c;
    }
}
