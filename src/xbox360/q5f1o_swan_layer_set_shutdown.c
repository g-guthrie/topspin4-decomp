/* Swing_DLL.xex 0x886DC400 (swan): shut down a layer set. Empties both buffers of each of the two
 * slots (+0x30, +0x34), then deletes the slots (their two buffers go back to the engine heap first),
 * clears and deletes the three-vector object (+8) and the four-vector object (+4, after emptying its
 * +8 list) and zeroes the remaining fields. LTCG route, /Oc.
 * The name stays fn_: a draft caller (me_886E0D08) refers to it by that name. */
typedef unsigned int u32;
#ifdef _MSC_VER
#define Q5F1O_INL static __forceinline
#else
#define Q5F1O_INL static inline
#endif
typedef struct HeapRoot { char pad[0x24]; void *f24; } HeapRoot;
extern HeapRoot *lbl_88D45B38;
extern void *ts4_find_range_owner_8860D360(HeapRoot *heap, void *p);
extern void ts4_node_visit_8860DBC8(void *owner, void *p);
extern void fn_885651F8(void *p);
extern char *fn_88562DC0(char *dest, const char *src, unsigned n);
extern void ts4_clear_three_vectors_886C3658(void *self);
extern void ts4_clear_four_vectors_886C3820(void *self);

typedef struct Buf { char *begin; char *end; char *cap; } Buf;
typedef struct Slot { Buf a; char pad0c[0x20]; Buf b; } Slot;
typedef struct Obj Obj;
typedef struct ObjVt { void (*destroy)(Obj *self, int flags); } ObjVt;
typedef struct Ref { u32 v; } Ref;
typedef struct RefVec { Ref *begin; Ref *end; } RefVec;
struct Obj { const ObjVt *vt; u32 f4; RefVec refs; };
typedef struct Self {
    u32 f0;
    Obj *four;
    Obj *three;
    u32 fc;
    char pad10[0x20];
    Slot *slot[2];
} Self;

Q5F1O_INL char *q5f1o_copy(char *first, char *last, char *dest)
{
    if (first == last) {
        return dest;
    } else {
        unsigned n = (unsigned)(last - first);
        dest = fn_88562DC0(dest, first, n);
        return dest + n;
    }
}
Q5F1O_INL void q5f1o_clear(Buf *v) { v->end = q5f1o_copy(v->end, v->end, v->begin); }
Q5F1O_INL Ref *q5f1o_ref_copy(Ref *first, Ref *last, Ref *dest)
{
    int n;
    for (n = (int)(last - first); n > 0; n--)
        *dest++ = *first++;
    return dest;
}
Q5F1O_INL void q5f1o_ref_clear(RefVec *v) { v->end = q5f1o_ref_copy(v->end, v->end, v->begin); }
void fn_886DC400(Self *self);
void fn_886DC400(Self *self)
{
    int i;
    for (i = 0; i < 2; i++) {
        Slot *s = self->slot[i];
        q5f1o_clear(&s->b);
        q5f1o_clear(&s->a);
    }
    for (i = 0; i < 2; i++) {
        Slot *s = self->slot[i];
        if (s) {
            HeapRoot *h = lbl_88D45B38;
            void *p = s->b.begin;
            if (p) {
                if (h) {
                    void *r = ts4_find_range_owner_8860D360(h, p);
                    if (r) { ts4_node_visit_8860DBC8(r, p); h = lbl_88D45B38; }
                    else { ts4_node_visit_8860DBC8(h->f24, p); h = lbl_88D45B38; }
                } else {
                    fn_885651F8(p);
                }
            }
            p = s->a.begin;
            if (p) {
                if (h) {
                    void *r = ts4_find_range_owner_8860D360(h, p);
                    if (r) { ts4_node_visit_8860DBC8(r, p); h = lbl_88D45B38; }
                    else { ts4_node_visit_8860DBC8(h->f24, p); h = lbl_88D45B38; }
                } else {
                    fn_885651F8(p);
                }
            }
            {
                void *r = ts4_find_range_owner_8860D360(h, s);
                if (r)
                    ts4_node_visit_8860DBC8(r, s);
                else
                    ts4_node_visit_8860DBC8(h->f24, s);
            }
        }
        self->slot[i] = 0;
    }
    {
        Obj *o = self->three;
        o->f4 = 0;
        ts4_clear_three_vectors_886C3658(o);
    }
    if (self->three)
        self->three->vt->destroy(self->three, 1);
    self->three = 0;
    {
        Obj *o = self->four;
        q5f1o_ref_clear(&o->refs);
        o->f4 = 0;
        ts4_clear_four_vectors_886C3820(o);
    }
    if (self->four)
        self->four->vt->destroy(self->four, 1);
    self->four = 0;
    self->fc = 0;
    self->f0 = 0;
}
