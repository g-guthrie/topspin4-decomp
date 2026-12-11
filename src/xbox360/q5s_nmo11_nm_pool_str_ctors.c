/* Pool-allocated small string buffers ({first, last, end}): clear the three words, take the pool from
 * the registry global (ts4_if_call_seq_fn_88883CD0_8860D250, or 0 without a registry), allocate the
 * initial 8-element buffer (ts4_node_alloc_for_owner_88613570, owner = &end), set first = last = buf, end = buf + 8 and
 * write the terminator.
 *
 * Swing_DLL.xex 0x8816D1A8 (0x74, 8-bit elements, align 1)
 * Swing_DLL.xex 0x88152DF8 (0x74, 16-bit elements, align 2)
 *
 * Codegen notes: the initial clear of end goes through a pointer to the field (lever N); a direct
 * store schedules `addi r29,r3,8` above the first clear. LTCG /Oc with context pp1_pool_primer.c. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef unsigned short u16;
typedef struct Q5sNmo11PsBuf { u8 *first; u8 *last; u8 *end; } Q5sNmo11PsBuf;
typedef struct Q5sNmo11PsBufH { u16 *first; u16 *last; u16 *end; } Q5sNmo11PsBufH;
extern void *lbl_88D45B38;
extern u32 ts4_if_call_seq_fn_88883CD0_8860D250(void *reg);
extern void *ts4_node_alloc_for_owner_88613570(u32 pool, u32 size, u32 align, void *owner);

Q5sNmo11PsBuf *ts4_pool_str8_ctor_8816D1A8(Q5sNmo11PsBuf *s)
{
    u32 pool;
    u8 *p;
    s->first = 0;
    s->last = 0;
    { u8 **pe = &s->end; *pe = 0; }
    pool = lbl_88D45B38 != 0 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0;
    p = (u8 *)ts4_node_alloc_for_owner_88613570(pool, 8, 1, &s->end);
    s->first = p;
    s->last = p;
    s->end = p + 8;
    *p = 0;
    return s;
}

Q5sNmo11PsBufH *ts4_pool_str16_ctor_88152DF8(Q5sNmo11PsBufH *s)
{
    u32 pool;
    u16 *p;
    s->first = 0;
    s->last = 0;
    { u16 **pe = &s->end; *pe = 0; }
    pool = lbl_88D45B38 != 0 ? ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38) : 0;
    p = (u16 *)ts4_node_alloc_for_owner_88613570(pool, 0x10, 2, &s->end);
    s->first = p;
    s->last = p;
    s->end = p + 8;
    *p = 0;
    return s;
}
