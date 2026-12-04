/* eng r10: 0x8826B078 allocates n 0xAC-byte table records (count-prefixed array), sizes the pointer
   vector to n and fills it with the record addresses. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sEngTpRec { u8 body[0xac]; } Q5sEngTpRec;
typedef struct Q5sEngTpPool {
    Q5sEngTpRec **first;     /* +0x00 pointer vector */
    Q5sEngTpRec **last;      /* +0x04 */
    Q5sEngTpRec **cap;       /* +0x08 */
    Q5sEngTpRec *recs;       /* +0x0c */
    Q5sEngTpRec *recs_end;   /* +0x10 */
    Q5sEngTpRec **slots;     /* +0x14 */
} Q5sEngTpPool;

extern void *lbl_88D45B38;
void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, int align, int flags, int tag);
void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */
Q5sEngTpRec *ts4_ctor_three_tables_88271158(Q5sEngTpRec *s);
void ts4_u32vec_fill_insert_8826B928(Q5sEngTpPool *v, Q5sEngTpRec **pos, u32 n, Q5sEngTpRec **val);

#ifdef _MSC_VER
#define Q5S_ENG_TP_INLINE static __forceinline
#else
#define Q5S_ENG_TP_INLINE static inline
#endif

Q5S_ENG_TP_INLINE Q5sEngTpRec *q5s_eng_tp_new_array(u32 n)
{
    u32 *raw = (u32 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * sizeof(Q5sEngTpRec) + 4, 4, 0, 2);
    if (raw) {
        Q5sEngTpRec *arr = (Q5sEngTpRec *)(raw + 1);
        Q5sEngTpRec *p = arr;
        int i;
        *raw = n;
        for (i = (int)n - 1; i >= 0; --i) {
            ts4_ctor_three_tables_88271158(p);
            ++p;
        }
        return arr;
    }
    return 0;
}

Q5S_ENG_TP_INLINE Q5sEngTpRec **q5s_eng_tp_copy(Q5sEngTpRec **first, Q5sEngTpRec **last, Q5sEngTpRec **dest)
{
    if (last == first) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Q5sEngTpRec **)fn_88562DC0(dest, first, n);
        return (Q5sEngTpRec **)((char *)dest + n);
    }
}

void ts4_table_pool_init_8826B078(Q5sEngTpPool *self, u32 n)
{
    int i;
    self->recs = q5s_eng_tp_new_array(n);
    self->recs_end = self->recs + n;
    {
        Q5sEngTpRec *zero = 0;
        if (n < (u32)(self->last - self->first))
            self->last = q5s_eng_tp_copy(self->last, self->last, self->first + n);
        else
            ts4_u32vec_fill_insert_8826B928(self, self->last, n - (u32)(self->last - self->first), &zero);
    }
    {
        Q5sEngTpRec **p = self->first;
        self->slots = p;
        for (i = 0; i < (int)n; i++)
            *p++ = &self->recs[i];
    }
}
