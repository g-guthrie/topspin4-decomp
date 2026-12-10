/* nearmiss: 78 off, size 0x190 vs 0x18c (almost all a 4-byte shift; perm not run). Plain route /Oc. Blocker: the first uninitialised-copy loop (realloc arm). Target keeps the SOURCE pointer as the only induction variable and forms dest = (p - f) + cur with add. (null test on the record form), storing the second word with stwx through (cur+4); every C form tried (two pointers, named cur, char/integer offset arithmetic, index form, C++ placement new/templates, p declared first) makes the DEST pointer the induction and reads the source through lwzx. Also p/l land in r30/r29, target r29/r30. Solved here: the count of the assign-copy loops is not CSEd with n only when n comes from an inline size(o) on the memory fields while f/l are separate locals; the third arm must use o->first (not f) for mid. */
/* Swing_DLL.xex 0x881B8180: vector<8-byte pair>::operator= (first/last/end; allocate through fn_88263C38 on &end, free through ts4_destroy_owned_object). */
typedef unsigned int u32;
typedef struct Pair { u32 a; u32 b; } Pair;
typedef struct Vec { Pair *first; Pair *last; Pair *end; } Vec;
extern Pair *fn_88263C38(Pair **alloc, u32 n);
extern void ts4_destroy_owned_object(void *p);
static __inline void construct(Pair *p, const Pair *v) { if (p) { p->a = v->a; p->b = v->b; } }
static __inline Pair *ucopy(Pair *f, Pair *l, Pair *d) { for (; f != l; ++f, ++d) construct(d, f); return d; }
static __inline Pair *copy(Pair *f, Pair *l, Pair *d) { int n; for (n = l - f; n > 0; --n) *d++ = *f++; return d; }
static __inline u32 size(const Vec *v) { return v->last - v->first; }
Vec *ts4_pair8_vec_assign_881B8180(Vec *self, Vec *o)
{
    if (o != self) {
        u32 n = size(o);
        Pair *f = o->first, *l = o->last;
        if (n > (u32)(self->end - self->first)) {
            Pair *p = n ? fn_88263C38(&self->end, n) : 0;
            ucopy(f, l, p);
            ts4_destroy_owned_object(self->first);
            self->first = p;
            self->end = p + n;
        } else if (size(self) >= n) {
            copy(f, l, self->first);
        } else {
            Pair *mid = o->first + size(self);
            copy(o->first, mid, self->first);
            ucopy(o->first + size(self), o->last, self->last);
        }
        self->last = self->first + n;
    }
    return self;
}
