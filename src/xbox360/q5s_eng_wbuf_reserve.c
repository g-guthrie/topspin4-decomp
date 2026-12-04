/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): reserve for a zero-terminated u16 buffer {first, last, end}
 * (eng subsystem, Q5S round 3; wide-string sibling of me_ts4_u16_vec_reserve_8822A3D8.c).
 * Grows when n >= capacity - 1 (room for the terminator): throws length_error over 0x7FFFFFFE, allocates
 * n + 1 elements, moves the text, writes the terminator and releases the old block.
 * Route: LTCG (/Oc), context src/xbox360/pp1_pool_primer.c. Spec: work/specs/Q5S/q5s_eng_wbuf_reserve.json.
 *
 * The new last pointer is memmove's return value plus the byte count (`add r29, r3, r29`).
 */
typedef unsigned short Elem;
typedef struct Ts4WBuf {
    Elem *first;                                 /* +0x0 */
    Elem *last;                                  /* +0x4 */
    Elem *end;                                   /* +0x8 */
} Ts4WBuf;

extern char lbl_880D19E0[];                      /* length_error message */
Elem *ts4_if_call_seq_u32_lbl_88D45B38_8815C920(Elem **owner, unsigned int n);
void *fn_88562DC0(void *dst, const void *src, unsigned int n);   /* memmove */
void *fn_88562EF8(const char *msg);              /* build length_error */
void fn_88562E80(void *error);                   /* throw */
void ts4_destroy_owned_object(void *obj);

static __inline Elem *wbuf_copy(Elem *first, Elem *last, Elem *dest)
{
    unsigned int n;
    if (last == first)
        return dest;
    n = (char *)last - (char *)first;
    return (Elem *)((char *)fn_88562DC0(dest, first, n) + n);
}

/* Swing_DLL.xex 0x881AB5A0 */
void ts4_wbuf_reserve_881AB5A0(Ts4WBuf *v, unsigned int n)
{
    if (n >= (unsigned int)(v->end - v->first) - 1) {
        unsigned int cap;
        Elem *buf;
        Elem *last;
        if (n > 0x7FFFFFFEu)
            fn_88562E80(fn_88562EF8(lbl_880D19E0));
        cap = n + 1;
        buf = cap != 0 ? ts4_if_call_seq_u32_lbl_88D45B38_8815C920(&v->end, cap) : 0;
        last = wbuf_copy(v->first, v->last, buf);
        *last = 0;
        ts4_destroy_owned_object(v->first);
        v->first = buf;
        v->last = last;
        v->end = buf + cap;
    }
}
