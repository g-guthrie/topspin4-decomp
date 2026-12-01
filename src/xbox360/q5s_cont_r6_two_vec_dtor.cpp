/* 0x88178378: destructor of an object holding two POD vectors (+0x0C: 0x60-byte 16-aligned items,
 * +0x18: 0x1C-byte items). The body clears both (erase(begin, end), whose copy(end, end, begin) loop stays in
 * the code), then the member destructors free the buffers in reverse order. The 16-byte alignment of the
 * 0x60 item is what turns its copy into the inline ldu/stdu loop (a plain 8-aligned item calls memcpy);
 * stepping the source before the destination gives the addi order. */
#ifdef _MSC_VER
#define TS4_ALIGN16 __declspec(align(16))
#else
#define TS4_ALIGN16 __attribute__((aligned(16)))
#endif
extern "C" void ts4_destroy_owned_object(void *p);

template <class T> static inline T *pod_vec_copy(T *s, T *e, T *d)
{
    for (int n = (int)(e - s); 0 < n; --n, ++s, ++d)
        *d = *s;
    return d;
}
template <class T> struct Ts4PodVec {
    T *first, *last, *end;
    T *erase(T *f, T *l) { last = pod_vec_copy(l, last, f); return f; }
    void clear() { erase(first, last); }
    ~Ts4PodVec() { if (first) ts4_destroy_owned_object(first); }
};
struct Ts4Item60 { TS4_ALIGN16 float f[24]; };   /* 0x60 */
struct Ts4Item1C { int w[7]; };                   /* 0x1C */
struct Ts4TwoVecOwner {
    unsigned int f00, f04, f08;
    Ts4PodVec<Ts4Item60> a;   /* +0x0C */
    Ts4PodVec<Ts4Item1C> b;   /* +0x18 */
    ~Ts4TwoVecOwner() { a.clear(); b.clear(); }
};
/* Instantiates the destructor (0x88178378) for the check. */
extern "C" void ts4_two_vec_owner_destroy(Ts4TwoVecOwner *o) { o->~Ts4TwoVecOwner(); }
