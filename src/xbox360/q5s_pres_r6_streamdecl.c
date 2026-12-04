/* Swing_DLL.xex 0x88891030: builds a 2-element stream description (two {3,3,format} entries 0x2000/0x2C00) in a pool
 * RawBuf, allocates count zeroed 12-byte slots (count cookie, pool 2), creates the 0x30-byte resource from the
 * description and frees the description buffer. LTCG (/Oc): fn_check_ltcg.py <src> ts4_pres_build_stream_decl_88891030=0x88891030 --flags /Oc --auto-context. */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
extern void *lbl_88D45B38;
extern unsigned int lbl_88CACF08;
void *KeTlsGetValue(unsigned int index);
void fn_8841A590(void *allocator, void *object, unsigned int size, int kind);
void *fn_8841A510(void *allocator, unsigned int size, int kind);
typedef struct RawBuf { void *data; int count; int capFlags; } RawBuf;
void fn_8841C5E8(RawBuf *b, unsigned int newCap, unsigned int elemSize);
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 alignment, u32 flags, u32 pool);
typedef struct Elem { int a, b, c; } Elem;
typedef struct Decl { int n; RawBuf b; } Decl;
typedef struct Res { int h0; unsigned short size; } Res;
void *fn_88401A58(Res *r, Decl *d);
typedef struct Owner { void *res; int count; Elem *items; } Owner;

static __forceinline Elem *new_elems(int count)
{
    u32 *value = (u32 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, count * 12 + 4, 4, 0, 2);
    if (value != 0) {
        int i;
        Elem *cur;
        value[0] = count;
        cur = (Elem *)(value + 1);
        for (i = count - 1; i >= 0; i--) {
            cur->a = 0;
            cur->b = 0;
            cur->c = 0;
            cur++;
        }
        return (Elem *)(value + 1);
    }
    return 0;
}

void ts4_pres_build_stream_decl_88891030(Owner *self, int count)
{
    Decl d;
    Elem *items;
    Res *r;
    d.b.data = 0;
    d.b.count = 0;
    d.b.capFlags = (int)0x80000000;
    d.n = 2;
    fn_8841C5E8(&d.b, 2, 12);
    d.b.count = 2;
    ((Elem *)d.b.data)[0].a = 3;
    ((Elem *)d.b.data)[0].b = 3;
    ((Elem *)d.b.data)[0].c = 0x2000;
    ((Elem *)d.b.data)[1].a = 3;
    ((Elem *)d.b.data)[1].b = 3;
    ((Elem *)d.b.data)[1].c = 0x2C00;
    self->count = count;
    items = new_elems(count);
    self->items = items;
    {
        void *alloc = KeTlsGetValue(lbl_88CACF08);
        r = (Res *)fn_8841A510(alloc, 0x30, 0x3E);
    }
    r->size = 0x30;
    self->res = fn_88401A58(r, &d);
    if ((d.b.capFlags & (int)0x80000000) == 0) {
        unsigned int cap = d.b.capFlags & 0x3FFFFFFF;
        void *alloc = KeTlsGetValue(lbl_88CACF08);
        fn_8841A590(alloc, d.b.data, cap * 12, 0x17);
    }
}
