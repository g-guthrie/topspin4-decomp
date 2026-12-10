/* nearmiss: 11 off (perm best 11); fill_insert arg order (subf r5 before addi r6), key store and handle store scheduling in loop; LTCG auto-context same */
typedef unsigned int u32;
typedef struct Handle12 { u32 a, b, c; } Handle12;
typedef struct Obj Obj;
typedef struct ObjVt { void *s0; Obj *(*create)(Obj *); void *s2[2]; void (*bind)(Obj *, Handle12); } ObjVt;
struct Obj { const ObjVt *vt; u32 key; u32 p8[5]; void *owner; };
typedef struct Reg { Obj **first; Obj **last; Obj **end; u32 pc; Obj *dflt; } Reg;
typedef struct Res Res;
typedef struct ResVt { void *slot[15]; u32 (*find)(Res *r, u32 *key); } ResVt;
struct Res { const ResVt *vt; };
typedef struct Tab { int off; int count; } Tab;
typedef struct Src Src;
typedef struct SrcVt { void *slot[19]; Tab *(*root)(Src *s, u32 i); } SrcVt;
struct Src { const SrcVt *vt; char p4[0x20]; char *base; char p28[0xc]; Res *res; };
typedef struct Vec { Obj **first; Obj **last; Obj **end; } Vec;
typedef struct Self { char p0[0x2c]; Src *src; Tab *tab; Vec items; } Self;
extern Reg *lbl_88D45B20;
void ts4_u32vec_fill_insert_88281CA8(Vec *v, Obj **where, unsigned int count, Obj *const *val);
void *fn_88562DC0(void *dst, const void *src, unsigned int n);
void fn_887F9168(Self *self);

static __inline Obj **copy_ptrs(Obj **first, Obj **last, Obj **dest)
{
    if (first == last) {
        return dest;
    } else {
        unsigned int n = (unsigned int)((char *)last - (char *)first);
        dest = (Obj **)fn_88562DC0(dest, first, n);
        return (Obj **)((char *)dest + n);
    }
}
static __inline void resize(Vec *v, unsigned int n, Obj *val)
{
    unsigned int size = v->last - v->first;
    if (n < size)
        v->last = copy_ptrs(v->last, v->last, v->first + n);
    else
        ts4_u32vec_fill_insert_88281CA8(v, v->last, n - size, &val);
}
static __inline Obj *find(Reg *r, u32 key)
{
    Obj *f = 0;
    Obj **p;
    for (p = r->first; p != r->last; ++p) {
        if ((*p)->key == key) {
            f = *p;
            break;
        }
    }
    if (f == 0)
        f = r->dflt;
    return f;
}
static __inline Obj *create(u32 key)
{
    Obj *f = find(lbl_88D45B20, key);
    return f == 0 ? 0 : f->vt->create(f);
}
typedef struct Rec { u32 w[7]; } Rec;
static __inline void h_init(Handle12 *h, u32 a, u32 b, u32 c) { h->a = a; h->b = b; h->c = c; }
static __inline Handle12 h_make(u32 a, u32 b, u32 c) { Handle12 h; h.a = a; h.b = b; h.c = c; return h; }
void fn_887F9168(Self *self)
{
    int i, n;
    Obj *zero;
    u32 key;
    Tab *root = self->src->vt->root(self->src, 0); zero = 0;
    self->tab = (Tab *)((char *)root + root->off);
    { Tab * t838 = self->tab; resize(&self->items, t838->count, 0); }
    { Tab * t191 = self->tab; n = t191->count; }
    for (i = 0; n > i; i++) {
        Handle12 h;
        Obj *o;
        Src *s = self->src;
        Tab *t = self->tab;
        char *rec = (char *)t + (i * 0x1c + t->off);
        key = 0x28C984F5;
        h_init(&h, s->res->vt->find(s->res, &key), rec - s->base, (u32)s);
        o = create(0x96A40C48);
        o->owner = self;
        o->vt->bind(o, h);
        self->items.first[i] = o;
    }
    self->tab = 0;
}
