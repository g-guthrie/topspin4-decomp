/* nearmiss: size 0xcc vs 0xd4 (2 instructions short, ~30 listed off by shift); perm not run.
 * Swing_DLL.xex 0x88871368 (glue): resize the 24-byte track vector to src->count with a default
 * element ({0,0,0} + empty inner vector), destroy the temporary, then ts4_track_reset_888711F8 on
 * every element. LTCG /Oc; contexts q5s_eng_vec24_erase.c, me_ts4_vector40_assign_881AA1A8.c,
 * tw2_881A8D28.c, q5s_eng_r9_vec3list_insert.c, q5f1l_math_track_reset.c; includes the erase,
 * insert_n and track_reset callees; NO pp1_pool_primer.c (0.0f must come from g_ts4_event_value)
 * and NO cx26_core_b.c (ts4_destroy_owned_object would be inlined).
 * Blocker: the target keeps the temporary's inner `first` in r30 (`mr r30,r9` next to the zero
 * stores), reloads it from the stack only after the insert call and branches from the erase path
 * straight to `cmplwi r30,0`. Here the field is reloaded on both paths (lwz r3,0x5c(r1)), and an
 * explicit `owned` local makes the compiler thread the erase path past the test instead.
 * Target store order of the inner vector is last, cap, first.
 * Tried: const-ref / by-value / local default element, aggregate without ctor/dtor, nested inner
 * vector type, explicit owned pointer (constant and forwarded), noalias probe on erase. */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
struct Q5f2kTrSrc { char pad00[0x68]; u32 count; };
struct Q5f2kTrack;
extern "C" {
void ts4_destroy_owned_object(void *p);
void ts4_track_reset_888711F8(Q5f2kTrack *t, const Q5f2kTrSrc *src);
struct Q5f2kTrVec;
Q5f2kTrack *ts4_elem24_vec_erase_881A7998(Q5f2kTrVec *v, Q5f2kTrack *dst, Q5f2kTrack *src);
void ts4_vector_vec3list_insert_n_881A8668(Q5f2kTrVec *self, Q5f2kTrack *pos, u32 n, const Q5f2kTrack *x);
}
struct Q5f2kTrList {
    void *first;
    void *last;
    void *cap;
    Q5f2kTrList() : first(0), last(0), cap(0) {}
    ~Q5f2kTrList() { if (first != 0) ts4_destroy_owned_object(first); }
};
struct Q5f2kTrack {
    float x, y, z;
    Q5f2kTrList list;
    Q5f2kTrack() : x(0.0f), y(0.0f), z(0.0f) {}
};
struct Q5f2kTrVec {
    Q5f2kTrack *first;
    Q5f2kTrack *last;
    u32 size() const { return (u32)(last - first); }
    Q5f2kTrack *begin() { return first; }
    Q5f2kTrack *end() { return last; }
    __forceinline void resize(u32 n, const Q5f2kTrack &x)
    {
        if (n < size()) ts4_elem24_vec_erase_881A7998(this, begin() + n, end());
        else ts4_vector_vec3list_insert_n_881A8668(this, end(), n - size(), &x);
    }
    __forceinline void resize(u32 n) { resize(n, Q5f2kTrack()); }
};
extern "C" void fn_88871368(Q5f2kTrVec *v, const Q5f2kTrSrc *src)
{
    v->resize(src->count);
    for (Q5f2kTrack *p = v->begin(), *e = v->end(); p != e; ++p)
        ts4_track_reset_888711F8(p, src);
}
