/* nearmiss: 3 off (perm: see final report), plain route; fn_887D73C0 (glue, pick random item).
 * Remaining: `list[rng(n)]` on the stack array: the original emits
 * `addi r10,sp,0x88; slwi r9,r3,2; lwzx r30,r9,r10`; here base and index registers are swapped.
 * 14 spellings of the index expression and numbering pads 0-9 gave no change.
 * The non-empty test `srawi.; beq` needs `(u32)size > 0`.
 */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef struct Key { u32 v; } Key;
typedef struct Obj Obj;
typedef struct ObjVt { void *slot[9]; Key *(*key)(Key *out, Obj *o); } ObjVt;
struct Obj { ObjVt *vt; };
typedef struct Vec { Obj **first; Obj **last; Obj **end; } Vec;
typedef struct Self { char p0[0xd8]; void *source; } Self;
typedef struct Root { char p0[0x228]; u32 rng; } Root;
extern Root *lbl_88D45B1C;
void fn_888AF8A0(void *source, Key *group, Key *id, Vec *out);
u32 fn_88607FB0(void *rng, u32 n);
void fn_887D3C88(Self *self, Key *key);
void ts4_destroy_owned_object(void *obj);
void fn_887D73C0(Self *self);
static __forceinline void vec_init(Vec *v) { v->first = 0; v->last = 0; v->end = 0; }
static __forceinline void vec_free(Vec *v) { if (v->first) ts4_destroy_owned_object(v->first); }
static __forceinline u32 vec_size(Vec *v) { return v->last - v->first; }
static __forceinline u32 pick(void *rng, u32 n) { return n != 0 ? fn_88607FB0(rng, n) : 0; }
void fn_887D73C0(Self *self)
{
    Vec a, b, c;
    Vec *list[3];
    u32 n;
    vec_init(&a);
    vec_init(&b);
    vec_init(&c);
    {
        Key id, group;
        id.v = 0x04C901D9;
        group.v = 0xDFA2AFF1;
        fn_888AF8A0(self->source, &group, &id, &a);
    }
    {
        Key group, id;
        group.v = 0xDFA2AFF1;
        id.v = 0x716D7BFE;
        fn_888AF8A0(self->source, &group, &id, &b);
    }
    {
        Key group, id;
        group.v = 0xDFA2AFF1;
        id.v = 0x273C15B1;
        fn_888AF8A0(self->source, &group, &id, &c);
    }
    n = 0;
    list[0] = 0;
    list[1] = 0;
    list[2] = 0;
    if (vec_size(&a) > 0)
        list[n++] = &a;
    if (vec_size(&b) > 0)
        list[n++] = &b;
    if (vec_size(&c) > 0)
        list[n++] = &c;
    if (n != 0) {
        void *rng = &lbl_88D45B1C->rng;
        Vec *v = list[fn_88607FB0(rng, n)];
        Obj *o = v->first[pick(rng, vec_size(v))];
        Key tmp;
        fn_887D3C88(self, o->vt->key(&tmp, o));
    }
    vec_free(&c);
    vec_free(&b);
    vec_free(&a);
}
