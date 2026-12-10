/* nearmiss: 2 off (perm best 2); addi r28,r25,0x9c vs stw r7,0x50(r1) order swapped; needs 3 pad locals */
typedef unsigned int u32;
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5f2cShell8 { const void *vt; u32 w; } Q5f2cShell8;
typedef struct Q5f2cShell8Vec { Q5f2cShell8 *first; Q5f2cShell8 *last; Q5f2cShell8 *end; } Q5f2cShell8Vec;
typedef struct Q5f2cWordVec { u32 *first; u32 *last; u32 *end; } Q5f2cWordVec;
typedef struct Q5f2cRel2c { int off; int count; } Q5f2cRel2c;
typedef struct Q5f2cInputOwner {
    char pad0[0x70];
    Q5f2cRel2c *defs;       /* +0x70 */
    char pad74[0x18];
    char pairs[0x10];       /* +0x8c */
    Q5f2cShell8Vec shells;  /* +0x9c */
    Q5f2cWordVec words;     /* +0xa8 */
} Q5f2cInputOwner;
extern const char lbl_880D6B70[];
extern void fn_8890EBB8(void *o);
extern Q5f2cShell8 *ts4_dc8_erase_8826B830(Q5f2cShell8Vec *v, Q5f2cShell8 *first, Q5f2cShell8 *last);
extern void ts4_vector_shell8_insert_n_8826BA70(Q5f2cShell8Vec *v, Q5f2cShell8 *where, u32 n, const Q5f2cShell8 *val);
extern void ts4_loop_call_seq_u32_off4_8890DFC8(Q5f2cShell8 *shell, void *def);
extern u32 *ts4_if_call_seq_u32_lbl_88D45B38_88162340(u32 **end_of_storage, u32 n);
extern void *fn_88562DC0(void *dst, const void *src, u32 n);
extern void ts4_destroy_owned_object(void *p);

static __forceinline void q5f2c_shell8_resize(Q5f2cShell8Vec *v, u32 n, const Q5f2cShell8 *x)
{
    if (n < (u32)(v->last - v->first))
        ts4_dc8_erase_8826B830(v, v->first + n, v->last);
    else
        ts4_vector_shell8_insert_n_8826BA70(v, v->last, n - (v->last - v->first), x);
}
static __forceinline u32 *q5f2c_word_alloc(Q5f2cWordVec *v, u32 n)
{
    return n != 0 ? ts4_if_call_seq_u32_lbl_88D45B38_88162340(&v->end, n) : 0;
}
static __forceinline u32 *q5f2c_word_alloc_copy(Q5f2cWordVec *v, u32 n, u32 *first, u32 *last)
{
    u32 *r = q5f2c_word_alloc(v, n);
    if (last != first) fn_88562DC0(r, first, (char *)last - (char *)first);
    return r;
}
static __forceinline void q5f2c_word_reserve(Q5f2cWordVec *v, u32 n)
{
    if ((u32)(v->end - v->first) < n) {
        const u32 old_size = v->last - v->first;
        u32 *tmp;
        if (v->first) {
            tmp = q5f2c_word_alloc_copy(v, n, v->first, v->last);
            ts4_destroy_owned_object(v->first);
        } else {
            tmp = q5f2c_word_alloc(v, n);
        }
        v->first = tmp;
        v->last = tmp + old_size;
        v->end = tmp + n;
    }
}

void ts4_input_owner_rebuild_shells_88690920(Q5f2cInputOwner *self)
{
    Q5f2cShell8 none;
    Q5f2cRel2c *defs;
    int n;
    int i; int pad0 = 0; int pad1 = 0; int pad2 = 0;
    fn_8890EBB8(self->pairs);
    none.w = 0;
    none.vt = lbl_880D6B70;
    defs = self->defs;
    n = defs->count;
    q5f2c_shell8_resize(&self->shells, n, &none);
    for (i = 0; i < n; i++)
        ts4_loop_call_seq_u32_off4_8890DFC8(&self->shells.first[i], (char *)defs + (defs->off + i * 0x2c));
    q5f2c_word_reserve(&self->words, n << 2); (void)pad0; (void)pad1; (void)pad2;
}
