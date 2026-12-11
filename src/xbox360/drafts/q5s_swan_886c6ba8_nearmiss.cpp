/* nearmiss: 149 off, mostly shifted (0x886C6BA8, LTCG /Oc /DZV=3 /DZL=0, --context src/xbox360/pp1_pool_primer.c; first half incl. the min() fsel table select matches in shape); blocker: second select - the target keeps max(0, t - 0.05) as mfcr/lfsx/fsel and then compares the result with zero, storing it only on the not-expired path; every source form that compares the selected value directly is branch-threaded by cl (no fsel), only store-then-reload (ZV=3) keeps the fsel but stores before the compare; the target also keeps zero in callee-saved f31 over the memmove call where cl reloads it. 14 forms tried (ZV 0-13, ZL 0-2). */
/* 0x886C6BA8: swan timed-id table update (Swing_DLL.xex, LTCG, /Oc). */
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" {
void *fn_88562DC0(void *dst, const void *src, u32 n);
}
static const float q5s_swan_timed_zero = 0.0f;
#ifndef ZA
#define ZA q5s_swan_timed_zero
#endif
#ifndef _MSC_VER
#define __forceinline inline
#endif
static inline float q5s_swan_timed_max(float a, float b) { return (a - b >= q5s_swan_timed_zero) ? a : b; }
static inline float q5s_swan_timed_min(float a, float b) { return (a - b >= q5s_swan_timed_zero) ? b : a; }

static inline void q5s_swan_timed_set(float *p, float v) { *p = v; }
static inline bool q5s_swan_timed_eq(float a, float b) { return a == b; }
struct Q5sSwanTimed_Entry { int id; float t; };
struct Q5sSwanTimed_Arr {
    int off;
    u32 count;
    u32 cap;
    __forceinline Q5sSwanTimed_Entry *begin()
    {
        Q5sSwanTimed_Entry *p = 0;
        if (off != -1) p = (Q5sSwanTimed_Entry *)((char *)this + off);
        return p;
    }
    __forceinline Q5sSwanTimed_Entry *end()
    {
        Q5sSwanTimed_Entry *p = 0;
        if (off != -1) p = (Q5sSwanTimed_Entry *)((char *)this + off + count * 8);
        return p;
    }
    __forceinline Q5sSwanTimed_Entry *at(u32 i)
    {
        Q5sSwanTimed_Entry *p = 0;
        if (off != -1) p = (Q5sSwanTimed_Entry *)((char *)this + off + i * 8);
        return p;
    }
    __forceinline Q5sSwanTimed_Entry *back() { return (Q5sSwanTimed_Entry *)((char *)this + off + count * 8) - 1; }
    __forceinline void erase(u32 first, u32 last)
    {
        if (first < last && last <= count) {
            u32 n = last - first;
            if (last < count) {
                Q5sSwanTimed_Entry *p = at(first);
                fn_88562DC0(p, p + n, (count - last) * 8);
            }
            count -= n;
        }
    }
    __forceinline void remove_at(u32 i) { erase(i, i + 1); }
    __forceinline void pop() { if (count != 0) remove_at(count - 1); }
};
struct Q5sSwanTimed_Ctx { u8 pad0[0x50c]; Q5sSwanTimed_Arr arr; };
struct Q5sSwanTimed_Mid { u8 pad0[0x14]; Q5sSwanTimed_Ctx *ctx; };
struct Q5sSwanTimed_Self { u8 pad0[0x18]; Q5sSwanTimed_Mid *mid; };

extern "C" void ts4_swan_timed_ids_update_886C6BA8(Q5sSwanTimed_Self *self, int id)
{
    Q5sSwanTimed_Ctx *c = self->mid->ctx;
#if ZL == 1
    float zero = q5s_swan_timed_zero;
#elif ZL == 2
    float zero = 0.0f;
#else
#define zero q5s_swan_timed_zero
#endif
    if (id >= 0) {
        Q5sSwanTimed_Arr *a = &c->arr;
        float lim = 1.0f;
        float best = lim;
        Q5sSwanTimed_Entry *min = 0;
        Q5sSwanTimed_Entry *end = a->end();
        Q5sSwanTimed_Entry *e;
        for (e = a->begin(); e != end; e++) {
            if (e->id == id) {
                e->t = q5s_swan_timed_min(lim, e->t + 0.06666667014360428f);
                goto done;
            }
            if (e->t < best) {
                best = e->t;
                min = e;
            }
        }
        if (c->arr.count == c->arr.cap) {
            min->t = 0.06666667014360428f;
            min->id = id;
        } else {
            c->arr.count++;
            Q5sSwanTimed_Entry *n = a->back();
            n->t = 0.06666667014360428f;
            n->id = id;
        }
    }
done:
    Q5sSwanTimed_Arr *a = &c->arr;
#if ZV >= 7
    for (Q5sSwanTimed_Entry *e = a->begin(); e != a->end();) {
        bool erased = false;
        if (e->id != id) {
            float v = q5s_swan_timed_max(ZA, e->t - 0.05000000074505806f);
#if ZV == 7
            if (v != zero) {
                e->t = v;
            } else {
                *e = *a->back();
                a->pop();
                erased = true;
            }
#elif ZV == 8
            bool dead = v == q5s_swan_timed_zero;
            if (!dead)
                e->t = v;
            if (dead) {
                *e = *a->back();
                a->pop();
                erased = true;
            }
#elif ZV == 10
            struct { float f; } w;
            w.f = v;
            if (w.f == zero) {
                *e = *a->back();
                a->pop();
                erased = true;
            } else {
                e->t = w.f;
            }
#elif ZV == 11
            float w;
            q5s_swan_timed_set(&w, v);
            if (w == zero) {
                *e = *a->back();
                a->pop();
                erased = true;
            } else {
                e->t = w;
            }
#elif ZV == 12
            if (0.0f == v) {
                *e = *a->back();
                a->pop();
                erased = true;
            } else {
                e->t = v;
            }
#elif ZV == 13
            if (v > zero) {
                e->t = v;
            } else if (v == zero) {
                *e = *a->back();
                a->pop();
                erased = true;
            } else {
                e->t = v;
            }
#elif ZV == 9
            if (q5s_swan_timed_eq(v, q5s_swan_timed_zero)) {
                *e = *a->back();
                a->pop();
                erased = true;
            } else {
                e->t = v;
            }
#endif
        }
        if (!erased)
            e++;
    }
}
#else
    for (Q5sSwanTimed_Entry *e = a->begin(); e != a->end();) {
        bool erased = false;
        if (e->id != id) {
#if ZV == 1
            float v = q5s_swan_timed_max(0.0f, e->t - 0.05000000074505806f);
            if (v == 0.0f) {
#elif ZV == 2
            float v = q5s_swan_timed_max(ZA, e->t - 0.05000000074505806f);
            if (v == 0.0f) {
#elif ZV == 3
            e->t = q5s_swan_timed_max(q5s_swan_timed_zero, e->t - 0.05000000074505806f);
            if (e->t == zero) {
#elif ZV == 4
            float v = q5s_swan_timed_max(0.0f, e->t - 0.05000000074505806f);
            if (v == zero) {
#else
            float v = q5s_swan_timed_max(ZA, e->t - 0.05000000074505806f);
            if (v == zero) {
#endif
                *e = *a->back();
                a->pop();
                erased = true;
            } else {
#if ZV != 3
                e->t = v;
#endif
            }
        }
        if (!erased)
            e++;
    }
}
#endif
