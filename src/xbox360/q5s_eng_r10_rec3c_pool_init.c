/* eng r10: 0x8826AD10 allocates n 0x3C-byte records (count-prefixed array, inline constructor:
   vtable 0x880F43E8 and six zero words), sizes the pointer vector to n and fills it with the
   record addresses. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sEngR3cRec { void *vt; u32 w[6]; u8 rest[0x20]; } Q5sEngR3cRec;
extern char lbl_880F43E8[];
typedef struct Q5sEngR3cPool {
    Q5sEngR3cRec **first;     /* +0x00 pointer vector */
    Q5sEngR3cRec **last;      /* +0x04 */
    Q5sEngR3cRec **cap;       /* +0x08 */
    Q5sEngR3cRec *recs;       /* +0x0c */
    Q5sEngR3cRec *recs_end;   /* +0x10 */
    Q5sEngR3cRec **slots;     /* +0x14 */
} Q5sEngR3cPool;

extern void *lbl_88D45B38;
void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, int align, int flags, int tag);
void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */
void ts4_u32vec_fill_insert_88281CA8(Q5sEngR3cPool *v, Q5sEngR3cRec **pos, u32 n, Q5sEngR3cRec **val);

#ifdef _MSC_VER
#define Q5S_ENG_R3C_INLINE static __forceinline
#else
#define Q5S_ENG_R3C_INLINE static inline
#endif

Q5S_ENG_R3C_INLINE Q5sEngR3cRec *q5s_eng_r3c_new_array(u32 n)
{
    u32 *raw = (u32 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * sizeof(Q5sEngR3cRec) + 4, 4, 0, 2);
    if (raw) {
        Q5sEngR3cRec *arr = (Q5sEngR3cRec *)(raw + 1);
        int i;
        *raw = n;
        {
        Q5sEngR3cRec *p = arr;
        int k = 0;
        for (i = (int)n - 1; i >= 0; --i) {
            arr[k].vt = lbl_880F43E8;
            p->w[0] = 0; p->w[1] = 0; p->w[2] = 0; p->w[3] = 0; p->w[4] = 0; p->w[5] = 0;
            ++p; ++k;
        }
        }
        return arr;
    }
    return 0;
}

Q5S_ENG_R3C_INLINE Q5sEngR3cRec **q5s_eng_r3c_copy(Q5sEngR3cRec **first, Q5sEngR3cRec **last, Q5sEngR3cRec **dest)
{
    if (last == first) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Q5sEngR3cRec **)fn_88562DC0(dest, first, n);
        return (Q5sEngR3cRec **)((char *)dest + n);
    }
}

void ts4_rec3c_pool_init_8826AD10(Q5sEngR3cPool *self, u32 n)
{ Q5sEngR3cPool* v = self; 
    int i;
    v->recs = q5s_eng_r3c_new_array(n);
    {  v->recs_end = v->recs + n; }
    {
        Q5sEngR3cRec *zero = 0;
        if (n < (u32)(v->last - v->first))
            v->last = q5s_eng_r3c_copy(v->last, v->last, v->first + n);
        else
            ts4_u32vec_fill_insert_88281CA8(v, v->last, n - (u32)(v->last - v->first), &zero);
    }
    {
        Q5sEngR3cRec **p = v->first;
        v->slots = p;
        for (i = 0; i < (int)n; i++)
            *p++ = &v->recs[i];
    }
}
