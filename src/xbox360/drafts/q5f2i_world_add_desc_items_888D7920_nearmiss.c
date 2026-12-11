/* nearmiss: 60 off by count, size 0x1c4 vs 0x1c8 (no perm run); 3 real points: begin() re-reads the rel word at 0(a) where the candidate reuses the end() load, found-path bne is threaded straight to the create call, and o is stored to its slot after the arg moves; the rest is register numbering from these. Reserve block and registry loop shapes match. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct Obj Obj;
typedef struct Self Self;
typedef struct Item { u32 w[14]; } Item;
typedef struct ObjVt { void *s0; Obj *(*create)(Obj *); void (*setup)(Obj *, Item *, Self *); } ObjVt;
struct Obj { ObjVt *vt; u32 key; };
typedef struct Vec { Obj **first; Obj **last; Obj **end; } Vec;
struct Self { char p0[0x268]; Vec objs; };
typedef struct Arr { int rel; int count; } Arr;
typedef struct Desc { u32 p0[2]; Arr items; } Desc;
typedef struct Reg { Obj **b; Obj **e; int pad[2]; Obj *def; } Reg;
extern Reg *lbl_88D45B20;
Obj **fn_88162340(Obj ***owner, unsigned int n);
void *fn_88562DC0(void *dst, const void *src, unsigned int n);
void ts4_destroy_owned_object(void *obj);
void fn_881898E8(Vec *v, Obj **o);
void fn_888D7920(Self *self, Desc *d);

static __forceinline unsigned int vsize(Vec *v) { return v->last - v->first; }
static __forceinline Obj **allocate(Vec *v, unsigned int n)
{
    return n != 0 ? fn_88162340(&v->end, n) : 0;
}
static __forceinline void reserve(Vec *v, unsigned int n)
{
    Obj **first = v->first;
    if ((unsigned int)(v->end - first) < n) {
        Obj **last = v->last;
        int size = v->last - v->first;
        if (first != 0) {
            Obj **buffer = allocate(v, n);
            if (last != first)
                fn_88562DC0(buffer, first, (char *)last - (char *)first);
            first = buffer;
            ts4_destroy_owned_object(v->first);
        } else {
            first = allocate(v, n);
        }
        v->first = first;
        v->last = first + size;
        v->end = first + n;
    }
}
static __forceinline Obj *find_by_key(Reg *s, unsigned k)
{
    Obj **e = s->e;
    Obj **i = s->b;
    for (; i != e; ++i) {
        if ((*i)->key == k)
            return *i;
    }
    return 0;
}
static __forceinline Obj *find_or_default(Reg *s, unsigned k)
{
    Obj *o = find_by_key(s, k);
    Obj *f;
    if (o)
        f = o;
    else
        f = s->def;
    return f;
}
static __forceinline Obj *create(u32 key)
{
    Obj *f = find_or_default(lbl_88D45B20, key);
    if (f)
        f = f->vt->create(f);
    return f;
}
static __forceinline Item *arr_end(Arr *a)
{
    Item *r = 0;
    if (a->rel != -1)
        r = (Item *)((char *)a + a->rel) + a->count;
    return r;
}
static __forceinline Item *arr_begin(Arr *a)
{
    Item *r = 0;
    if (a->rel != -1)
        r = (Item *)((char *)a + a->rel);
    return r;
}
void fn_888D7920(Self *self, Desc *d)
{
    Item *end, *it;
    reserve(&self->objs, vsize(&self->objs) + d->items.count);
    end = arr_end(&d->items);
    for (it = arr_begin(&d->items); it != end; ++it) {
        Obj *o = create(0x0ED83CF8);
        o->vt->setup(o, it, self);
        fn_881898E8(&self->objs, &o);
    }
}
