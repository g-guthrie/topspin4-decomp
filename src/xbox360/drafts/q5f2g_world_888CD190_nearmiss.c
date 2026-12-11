/* nearmiss: 10 off; blocker: scheduling of the next-element id store. Target keeps each `stw id(k+1)` after the three float stores of element k (and before the reload of first); every candidate hoists it above them (source order has no effect, 4 positions tried). Natural per-element access reloads first after every float store (26 off): in the original only the u32 stores force a reload. Also tried: set3 inline on a vec3 sub-struct (23), fill inline returning the next element (11), tail-struct view (16).
 * 0x888CD190: resize the 16-byte item vector at +0x20 to 3 (inline resize, zero item) and fill {0, .5, .5, 0}, {1, 0.71328, 0.85556, 0}, {2, 0.78828, 0.85694, 0}.
 * Found: 0.5 is addressed as (&g_ts4_event_value)[0x4d0/4] (shared base, lbl_8814B910); the zero item is an intrinsic memset (two std).
 * LTCG /Oc: --flags /Oc --include ts4_item16vec_fill_insert_8817FBB8 --context src/xbox360/q5f2c_cont_item16vec_fill_insert.c --context src/xbox360/me_ts4_vector_realloc_insert_882709C8.c --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
typedef struct T4 { u32 a, b, c, d; } T4;
typedef struct Rec { u32 id; float x, y, z; } Rec;
typedef struct Vec { Rec *first; Rec *last; Rec *cap; } Vec;
typedef struct Self { char pad[0x20]; Vec v; } Self;
extern float g_ts4_event_value;
extern float lbl_8814B910;
extern void ts4_item16vec_fill_insert_8817FBB8(Vec *v, Rec *where, u32 n, T4 *value);
static __forceinline Rec *t4_copy(Rec *first, Rec *last, Rec *dest)
{
    int n = last - first;
    for (; n > 0; --n) { *(T4 *)dest = *(T4 *)first; ++dest; ++first; }
    return dest;
}
static __forceinline void vec_resize(Vec *v, u32 n)
{
    T4 zero;
    u32 size;
    memset(&zero, 0, sizeof zero);
    size = v->last - v->first;
    if (n < size) {
        Rec *p = v->first + n;
        v->last = t4_copy(v->last, v->last, p);
    } else {
        ts4_item16vec_fill_insert_8817FBB8(v, v->last, n - size, &zero);
    }
}
void f(Self *self)
{
    Vec *v = &self->v;
    vec_resize(v, 3);
    v->first[0].id = 0;
    {
        Rec *r = v->first;
        r[0].z = g_ts4_event_value;
        r[0].x = (&g_ts4_event_value)[0x4d0 / 4];
        r[0].y = (&g_ts4_event_value)[0x4d0 / 4];
        r[1].id = 1;
    }
    {
        Rec *r = v->first;
        r[1].x = 0.7132812738418579f;
        r[1].y = 0.855555534362793f;
        r[1].z = g_ts4_event_value;
        r[2].id = 2;
    }
    {
        Rec *r = v->first;
        r[2].x = 0.788281261920929f;
        r[2].y = 0.8569444417953491f;
        r[2].z = g_ts4_event_value;
    }
}
