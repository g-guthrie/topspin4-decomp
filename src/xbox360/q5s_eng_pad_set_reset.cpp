/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): eng subsystem, Q5S round 3 (solver eng8). Route: LTCG (/Oc).
 * 0x8861AB88: reset a pad/slot set: reset the 6 + 3 0x23C-byte slots (release their handle via 0x8857A1E0),
 * free the buffer of every record not marked kept, erase all records (Dinkumware copy(last, last, first)),
 * clear the busy byte and move the tail vector at +0x10.
 * Codegen: implicit struct assignment of the 0x14-byte record gives the li 5/lwzu/stwu word loop; `end != p`
 * loop conditions give the cmplw end,p top test; `*dest = *first; ++first; ++dest;` orders the pointer bumps.
 */
typedef unsigned int u32;
typedef unsigned char u8;

struct Ts4HeapRoot {
    char pad_00[0x24];
    void *fallback;
    void Free(void *p);
};
extern "C" Ts4HeapRoot *lbl_88D45B38;
extern "C" void *ts4_find_range_owner_8860D360(Ts4HeapRoot *heap, void *p);
extern "C" void ts4_node_visit_8860DBC8(void *owner, void *p);
extern "C" void ts4_if_get_u32_lbl_88C32048_8857A1E0(void *h);
extern "C" void ts4_vec204_move_tail_881B9148(void *v);

inline void Ts4HeapRoot::Free(void *p)
{
    if (p) {
        void *r = ts4_find_range_owner_8860D360(this, p);
        if (r) ts4_node_visit_8860DBC8(r, p);
        else ts4_node_visit_8860DBC8(fallback, p);
    }
}

struct EngPadSlot {
    u32 f000;                /* +0x000 */
    u32 f004;
    u32 state;               /* +0x008 */
    char pad_00c[0x210 - 0xc];
    void *handle;            /* +0x210 */
    u32 f214, f218, f21c, f220, f224, f228, f22c, f230; /* +0x214 */
    u8 b234;                 /* +0x234 */
    char pad_235[0x23c - 0x235];
    void Reset()
    {
        f000 = 0;
        b234 = 0;
        f22c = 0;
        state = 4;
        f214 = 0;
        f218 = 0;
        f220 = 0;
        f224 = 0;
        if (handle) ts4_if_get_u32_lbl_88C32048_8857A1E0(handle);
        handle = 0;
    }
};

struct EngBufRec {
    u8 b0;
    u8 kept;                 /* +0x1 */
    u8 pad_2[6];
    u32 size;                /* +0x8 */
    void *buf;               /* +0xC */
    u32 f10;
};

struct EngBufVec { EngBufRec *first; EngBufRec *last; };

struct EngPadSet {
    char pad_00[0x8];
    u8 busy;                 /* +0x08 */
    char pad_09[0x10 - 0x9];
    char tail[0x14];         /* +0x10 */
    EngBufVec recs;          /* +0x24 */
    char pad_2c[0x30 - 0x2c];
    EngPadSlot a[6];         /* +0x30 */
    EngPadSlot b[3];         /* +0xD98 */
};

static inline EngBufRec *eng_rec_copy(EngBufRec *first, EngBufRec *last, EngBufRec *dest)
{
    for (int n = last - first; n > 0; --n)
        { *dest = *first; ++first; ++dest; }
    return dest;
}

extern "C" void ts4_pad_set_reset_8861AB88(EngPadSet *s)
{
    EngPadSlot *p;
    for (p = s->a; s->a + 6 != p; ++p)
        p->Reset();
    for (p = s->b; s->b + 3 != p; ++p)
        p->Reset();
    {
        EngBufRec *end = s->recs.last;
        EngBufVec *v = &s->recs;
        EngBufRec *r;
        for (r = v->first; end != r; ++r) {
            if (!r->kept) {
                lbl_88D45B38->Free(r->buf);
                r->buf = 0;
                r->size = 0;
            }
        }
        v->last = eng_rec_copy(v->last, v->last, v->first);
    }
    s->busy = 0;
    ts4_vec204_move_tail_881B9148(s->tail);
}
