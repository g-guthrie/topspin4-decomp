/* q5s anlz 0x887F2AF0: clear the shared sink's 8-byte item vector, then move every non-empty source's items into
 * it (push_back each, clear the source) and tell the source through vtable slot 7 (+0x1C). Marks the owner flushed
 * (+0x49 = 1) and not busy (+0x4B = 0). Plain route, /Oc.
 * Codegen: the emptiness test reads through the vector pointer and the copy loop through the source object, so the
 * loop re-reads `first` (lwz) and its end becomes the late clrrwi copy; the other 15 path combinations miss. */
typedef unsigned char u8;
typedef struct Q5sAnlzFlushItem { unsigned short w[4]; } Q5sAnlzFlushItem;
typedef struct Q5sAnlzFlushVec { Q5sAnlzFlushItem *first; Q5sAnlzFlushItem *last; Q5sAnlzFlushItem *end; } Q5sAnlzFlushVec;
typedef struct Q5sAnlzFlushSrc Q5sAnlzFlushSrc;
typedef struct Q5sAnlzFlushSrcVt { void *s[7]; void (*flushed)(Q5sAnlzFlushSrc *self); } Q5sAnlzFlushSrcVt;
struct Q5sAnlzFlushSrc {
    Q5sAnlzFlushSrcVt *vt;
    u8 pad04[0x74];
    Q5sAnlzFlushVec items;       /* +0x78 */
};
typedef struct Q5sAnlzFlushSink { u8 pad[0x3c]; Q5sAnlzFlushVec items; } Q5sAnlzFlushSink;
typedef struct Q5sAnlzFlushGlobal { u8 pad[0x20]; Q5sAnlzFlushSink *sink; } Q5sAnlzFlushGlobal;
typedef struct Q5sAnlzFlushOwner {
    u8 pad00[0x49];
    u8 flushed;                  /* +0x49 */
    u8 pad4a;
    u8 busy;                     /* +0x4B */
    u8 pad4c[0x78 - 0x4c];
    Q5sAnlzFlushSrc **srcs_first; /* +0x78 */
    Q5sAnlzFlushSrc **srcs_last;  /* +0x7C */
} Q5sAnlzFlushOwner;

extern Q5sAnlzFlushGlobal *lbl_88D45930;
extern void ts4_vector_grow_append_881B8728(Q5sAnlzFlushVec *v, Q5sAnlzFlushItem *where, const Q5sAnlzFlushItem *val);

static __inline Q5sAnlzFlushItem *q5s_anlz_flush_copy(Q5sAnlzFlushItem *first, Q5sAnlzFlushItem *last, Q5sAnlzFlushItem *dest)
{
    int n;
    for (n = last - first; 0 < n; --n) {
        *dest = *first;
        ++dest;
        ++first;
    }
    return dest;
}
static __inline void q5s_anlz_flush_erase(Q5sAnlzFlushVec *v, Q5sAnlzFlushItem *first, Q5sAnlzFlushItem *last)
{
    v->last = q5s_anlz_flush_copy(last, v->last, first);
}
static __inline void q5s_anlz_flush_clear(Q5sAnlzFlushVec *v)
{
    q5s_anlz_flush_erase(v, v->first, v->last);
}
static __inline void q5s_anlz_flush_push(Q5sAnlzFlushVec *v, const Q5sAnlzFlushItem *val)
{
    if (v->last != v->end) {
        if (v->last)
            *v->last = *val;
        v->last++;
    } else {
        ts4_vector_grow_append_881B8728(v, v->last, val);
    }
}

void ts4_anlz_flush_sources_887F2AF0(Q5sAnlzFlushOwner *self)
{
    Q5sAnlzFlushGlobal *g = lbl_88D45930;
    Q5sAnlzFlushSrc **it, **end;
    q5s_anlz_flush_clear(&g->sink->items);
    end = self->srcs_last;
    for (it = self->srcs_first; it != end; ++it) {
        Q5sAnlzFlushSrc *s = *it;
        Q5sAnlzFlushVec *v = &s->items;
        if (v->first != v->last) {
            {
                Q5sAnlzFlushItem *p = s->items.first, *e = s->items.last;
                for (; p != e; ++p)
                    q5s_anlz_flush_push(&g->sink->items, p);
            }
            q5s_anlz_flush_clear(v);
            s->vt->flushed(s);
        }
    }
    self->flushed = 1;
    self->busy = 0;
}
