/* eng r10: 0x8826AF48 allocates n 0x50-byte 16-aligned records (count-prefixed array with a
   16-byte prefix, inline constructor: vtable 0x880F43E0, six zero words at +0x18 and a zero byte at
   +0x40), sizes the pointer vector to n and fills it with the record addresses. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sEngR50Rec { void *vt; u8 pad04[0x14]; u32 w[6]; u8 pad30[0x10]; u8 flag; u8 pad41[0xf]; } Q5sEngR50Rec;
extern char lbl_880F43E0[];
typedef struct Q5sEngR50Pool {
    Q5sEngR50Rec **first;     /* +0x00 pointer vector */
    Q5sEngR50Rec **last;      /* +0x04 */
    Q5sEngR50Rec **cap;       /* +0x08 */
    Q5sEngR50Rec *recs;       /* +0x0c */
    Q5sEngR50Rec *recs_end;   /* +0x10 */
    Q5sEngR50Rec **slots;     /* +0x14 */
} Q5sEngR50Pool;

extern void *lbl_88D45B38;
void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, int align, int flags, int tag);
void *fn_88562DC0(void *dst, const void *src, u32 n);   /* memmove */
void ts4_u32vec_fill_insert_88281CA8(Q5sEngR50Pool *v, Q5sEngR50Rec **pos, u32 n, Q5sEngR50Rec **val);

#ifdef _MSC_VER
#define Q5S_ENG_R50_INLINE static __forceinline
#else
#define Q5S_ENG_R50_INLINE static inline
#endif

Q5S_ENG_R50_INLINE Q5sEngR50Rec *q5s_eng_r50_new_array(u32 n)
{
    u32 *raw = (u32 *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, n * sizeof(Q5sEngR50Rec) + 0x10, 0x10, 0, 2);
    if (raw) {
        Q5sEngR50Rec *arr = (Q5sEngR50Rec *)(raw + 4);
        int i;
        *raw = n;
        {
        Q5sEngR50Rec *p = arr;
        for (i = (int)n - 1; i >= 0; --i) {
            p->vt = lbl_880F43E0;
            p->w[0] = 0; p->w[1] = 0; p->w[2] = 0; p->w[3] = 0; p->w[4] = 0;
            p->flag = 0;
            p->w[5] = 0;
            ++p;
        }
        }
        return arr;
    }
    return 0;
}

Q5S_ENG_R50_INLINE Q5sEngR50Rec **q5s_eng_r50_copy(Q5sEngR50Rec **first, Q5sEngR50Rec **last, Q5sEngR50Rec **dest)
{
    if (last == first) {
        return dest;
    } else {
        u32 n = (u32)((char *)last - (char *)first);
        dest = (Q5sEngR50Rec **)fn_88562DC0(dest, first, n);
        return (Q5sEngR50Rec **)((char *)dest + n);
    }
}

void ts4_rec50_pool_init_8826AF48(Q5sEngR50Pool *self, u32 n)
{ u32 count = n;  Q5sEngR50Pool* v = self; 
    int i;
    v->recs = q5s_eng_r50_new_array(count);
    {  v->recs_end = v->recs + count; }
    {
        Q5sEngR50Rec *zero = 0;
        if (count < (u32)(v->last - v->first))
            v->last = q5s_eng_r50_copy(v->last, v->last, v->first + count);
        else
            ts4_u32vec_fill_insert_88281CA8(v, v->last, count - (u32)(v->last - v->first), &zero);
    }
    {
        Q5sEngR50Rec **p = v->first;
        v->slots = p;
        for (i = 0; i < (int)n; i++)
            *p++ = &v->recs[i];
    }
}
