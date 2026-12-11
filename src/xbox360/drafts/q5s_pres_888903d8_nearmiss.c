/* nearmiss: 88 off by count but one cause (LTCG --auto-context: me_ts4_raw_buf_regrow_8841C5E8.c, me_ts4_raw_buf_grow_double_8841C678.c, fk2_002.c /Ob1, pp1_pool_primer.c). The target keeps the resize size 0 in r28 (li r28,0 at entry, used by the branchless max select subfc/subfe/and and the count stores, plus a dead mr r11,r28); we fold the 0 into subfic/addme and materialise r28 late, which shifts the whole body. Everything after the two resizes lines up. Tried if-form max, local zero, non-inline helper, C++ Max<T> by value / by const ref (const ref gets li r28 early but a stack-based select); perm_auto -j1 132 candidates no gain. Blocker: the original resize helper (likely an engine vector template, subsystem cont) is not matched or typed anywhere, so its exact shape is unknown. */
typedef unsigned int u32;
extern unsigned int lbl_88CAD338;
extern float g_ts4_script_constants[];
void *KeTlsGetValue(unsigned int index);
typedef struct RawBuf { void *data; int count; int capFlags; } RawBuf;
void fn_8841C5E8(RawBuf *b, unsigned int newCap, unsigned int elemSize);
void fn_8841C678(RawBuf *b, unsigned int elemSize);
void ts4_get_u32_off0_8841C390(void *a0);
typedef struct PresLists { char _pad00[0x10]; RawBuf a; char _pad1c[0x34 - 0x1c]; RawBuf b; } PresLists;
struct PresTarget;
typedef struct PresTargetVt { char _pad00[0xc]; void (*update)(struct PresTarget *t, float v); } PresTargetVt;
typedef struct PresTarget { PresTargetVt *vt; } PresTarget;
typedef struct PresSync { char _pad00[8]; int target; PresLists *lists; } PresSync;

static __inline void buf_resize(RawBuf *b, int n)
{
    int cap = b->capFlags & 0x3FFFFFFF;
    if (n > cap) {
        int c2 = cap * 2;
        fn_8841C5E8(b, c2 > n ? c2 : n, 4);
    }
    b->count = n;
}

static __inline void buf_push(RawBuf *b, u32 v)
{
    if (b->count == (b->capFlags & 0x3FFFFFFF))
        fn_8841C678(b, 4);
    ((u32 *)b->data)[b->count] = v;
    b->count++;
}

void fn_888903D8(PresSync *self)
{
    PresTarget *t;
    if (self->target == 0)
        return;
    buf_resize(&self->lists->a, 0);
    buf_resize(&self->lists->b, 0);
    buf_push(&self->lists->a, ((u32 *)KeTlsGetValue(lbl_88CAD338))[0]);
    buf_push(&self->lists->b, ((u32 *)KeTlsGetValue(lbl_88CAD338))[1]);
    t = (PresTarget *)(long)self->target;
    t->vt->update(t, g_ts4_script_constants[56]);
    ts4_get_u32_off0_8841C390(KeTlsGetValue(lbl_88CAD338));
}
