/* std::vector<T>::_M_fill_insert (STLport, trivially copyable T) for 2-, 4- and 8-byte scalars: insert n copies of *x
 * before pos, in place when capacity allows, else through the matching reallocating insert
 * (eng subsystem, Q5S round 3). */
typedef unsigned int u32;
typedef struct EngU16 { unsigned short v; } EngU16;
typedef struct EngU32 { u32 v; } EngU32;
typedef struct EngU16Vec { EngU16 *first; EngU16 *last; EngU16 *end; } EngU16Vec;
typedef struct EngU32Vec { EngU32 *first; EngU32 *last; EngU32 *end; } EngU32Vec;
#ifndef _MSC_VER
typedef long long __int64;
#endif
typedef struct EngU64 { __int64 v; } EngU64;
/* vectors with a per-vector allocator handle between last and end */
typedef struct EngAllocU32Vec { EngU32 *first; EngU32 *last; void *alloc; EngU32 *end; } EngAllocU32Vec;
typedef struct EngAllocU64Vec { EngU64 *first; EngU64 *last; void *alloc; EngU64 *end; } EngAllocU64Vec;

extern void ts4_vector_realloc_insert_88263640(EngU16Vec *v, EngU16 *where, const EngU16 *val, unsigned n);
extern void ts4_vector_realloc_insert_8826E348(EngU32Vec *v, EngU32 *where, const EngU32 *val, unsigned n);
extern void ts4_vector_realloc_insert_88283878(EngU32Vec *v, EngU32 *where, const EngU32 *val, unsigned n);
extern void ts4_vector_realloc_insert_88235500(EngAllocU32Vec *v, EngU32 *where, const EngU32 *val, unsigned n);
extern void ts4_vector_realloc_insert_88234AB0(EngAllocU64Vec *v, EngU64 *where, const EngU64 *val, unsigned n);
/* reallocating inserts taking STLport's trailing at_end flag (always 0 here) */
extern void ts4_vector_realloc_insert_88263908(EngU32Vec *v, EngU32 *where, const EngU32 *val, unsigned n, unsigned char at_end);
extern void ts4_vector_realloc_insert_8826B718(EngU32Vec *v, EngU32 *where, const EngU32 *val, unsigned n, unsigned char at_end);
extern void ts4_vector_realloc_insert_8815C820(EngU16Vec *v, EngU16 *where, const EngU16 *val, unsigned n, unsigned char at_end);
extern void ts4_vector_realloc_insert_8825E9D0(EngAllocU32Vec *v, EngU32 *where, const EngU32 *val, unsigned n, unsigned char at_end);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */

/* trailing at_end argument (STLport _M_insert_overflow's __atend) */
#define ENG_AT_END0 , 0

#define ENG_FILL_INSERT(T, V, NAME, REALLOC, AT_END)                                                  \
static __inline void NAME##_ucopy(T *first, T *last, T *dest)                                   \
{                                                                                                \
    if (last != first)                                                                           \
        fn_88562DC0(dest, first, (u32)((char *)last - (char *)first));                           \
}                                                                                                \
static __inline void NAME##_copy_backward(T *first, T *last, T *result)                         \
{                                                                                                \
    int n = (int)((char *)last - (char *)first);                                                 \
    if (n > 0)                                                                                   \
        fn_88562DC0((char *)result - n, first, (u32)n);                                          \
}                                                                                                \
static __inline void NAME##_fill(T *first, T *last, T x)                                        \
{                                                                                                \
    for (; first != last; ++first)                                                               \
        *first = x;                                                                              \
}                                                                                                \
static __inline void NAME##_ufill_n(T *dest, u32 n, T x)                                        \
{                                                                                                \
    for (; n > 0; --n, ++dest)                                                                   \
        *dest = x;                                                                               \
}                                                                                                \
void NAME(V *self, T *pos, u32 n, const T *x)                                                   \
{                                                                                                \
    if (n != 0) {                                                                                \
        if ((u32)(self->end - self->last) >= n) {                                                \
            T x_copy = *x;                                                                       \
            const u32 elems_after = self->last - pos;                                            \
            T *old_finish = self->last;                                                          \
            if (elems_after > n) {                                                               \
                NAME##_ucopy(self->last - n, self->last, self->last);                            \
                self->last += n;                                                                 \
                NAME##_copy_backward(pos, old_finish - n, old_finish);                           \
                NAME##_fill(pos, pos + n, x_copy);                                               \
            } else {                                                                             \
                NAME##_ufill_n(self->last, n - elems_after, x_copy);                             \
                self->last += n - elems_after;                                                   \
                NAME##_ucopy(pos, old_finish, self->last);                                       \
                self->last += elems_after;                                                       \
                NAME##_fill(pos, old_finish, x_copy);                                            \
            }                                                                                    \
        } else {                                                                                 \
            REALLOC(self, pos, x, n AT_END);                                                     \
        }                                                                                        \
    }                                                                                            \
}

/* 0x88265010: vector<u16> */
ENG_FILL_INSERT(EngU16, EngU16Vec, ts4_u16vec_fill_insert_88265010, ts4_vector_realloc_insert_88263640, )
/* 0x8826BE98: vector<u32> */
ENG_FILL_INSERT(EngU32, EngU32Vec, ts4_u32vec_fill_insert_8826BE98, ts4_vector_realloc_insert_8826E348, )
/* 0x88281CA8: vector<u32> (second instantiation) */
ENG_FILL_INSERT(EngU32, EngU32Vec, ts4_u32vec_fill_insert_88281CA8, ts4_vector_realloc_insert_88283878, )
/* 0x88233940: vector<u32> with allocator handle */
ENG_FILL_INSERT(EngU32, EngAllocU32Vec, ts4_alloc_u32vec_fill_insert_88233940, ts4_vector_realloc_insert_88235500, )
/* 0x8822C6C0: vector<u64> with allocator handle */
ENG_FILL_INSERT(EngU64, EngAllocU64Vec, ts4_alloc_u64vec_fill_insert_8822C6C0, ts4_vector_realloc_insert_88234AB0, )
/* 0x88265530: vector<u32>, overflow insert with at_end = 0 */
ENG_FILL_INSERT(EngU32, EngU32Vec, ts4_u32vec_fill_insert_88265530, ts4_vector_realloc_insert_88263908, ENG_AT_END0)
/* 0x8826B928: vector<u32>, overflow insert with at_end = 0 */
ENG_FILL_INSERT(EngU32, EngU32Vec, ts4_u32vec_fill_insert_8826B928, ts4_vector_realloc_insert_8826B718, ENG_AT_END0)
/* 0x8815B9E8: vector<u16>, overflow insert with at_end = 0 */
ENG_FILL_INSERT(EngU16, EngU16Vec, ts4_u16vec_fill_insert_8815B9E8, ts4_vector_realloc_insert_8815C820, ENG_AT_END0)
/* 0x8822AAE8: vector<u32> with allocator handle, overflow insert with at_end = 0 */
ENG_FILL_INSERT(EngU32, EngAllocU32Vec, ts4_alloc_u32vec_fill_insert_8822AAE8, ts4_vector_realloc_insert_8825E9D0, ENG_AT_END0)
