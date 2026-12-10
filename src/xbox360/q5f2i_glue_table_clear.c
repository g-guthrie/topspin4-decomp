/* Swing_DLL.xex 0x88871620 (glue): clear the table object serialized by 0x88870DB0: reset the header
 * (88871198) and the part at +0xC, erase the 0x30-byte record vector at +0x1C and the 8-byte pair vector at
 * +0x3C (Dinkumware erase(begin, end): last = copy(last, last, first)), and reset the parts at +0x48 and
 * +0x2C. Plain route. */
typedef unsigned int u32;
typedef struct Q5f2iTcRec30 { char b[0x30]; } Q5f2iTcRec30;
typedef struct Q5f2iTcVec30 { Q5f2iTcRec30 *first, *last, *end; } Q5f2iTcVec30;
typedef struct Q5f2iTcPair { u32 a, b; } Q5f2iTcPair;
typedef struct Q5f2iTcVec8 { Q5f2iTcPair *first, *last, *end; } Q5f2iTcVec8;
typedef struct Q5f2iTcSelf {
    char p0[0xc];
    char fc[0x10];
    Q5f2iTcVec30 recs;
    u32 p28;
    char f2c[0x10];
    Q5f2iTcVec8 pairs;
    char f48[0x10];
} Q5f2iTcSelf;
extern void ts4_elem24_vec_clear_88871198(Q5f2iTcSelf *self);
extern void ts4_mvec_clear_8886FDB8(void *part);
extern void ts4_vec3_clear_88870B98(void *part);
extern void ts4_vec50_clear_88871310(void *part);
extern Q5f2iTcRec30 *ts4_rec30_copy_881A9BE8(Q5f2iTcRec30 *first, Q5f2iTcRec30 *last, Q5f2iTcRec30 *dest);
void ts4_glue_table_clear_88871620(Q5f2iTcSelf *self);
static __inline Q5f2iTcPair *q5f2i_tc_copy8(Q5f2iTcPair *first, Q5f2iTcPair *last, Q5f2iTcPair *dest)
{
    int n;
    for (n = last - first; 0 < n; --n, ++first, ++dest) *dest = *first;
    return dest;
}
static __inline void q5f2i_tc_clear30(Q5f2iTcVec30 *v) { v->last = ts4_rec30_copy_881A9BE8(v->last, v->last, v->first); }
static __inline void q5f2i_tc_clear8(Q5f2iTcVec8 *v) { v->last = q5f2i_tc_copy8(v->last, v->last, v->first); }
void ts4_glue_table_clear_88871620(Q5f2iTcSelf *self)
{
    ts4_elem24_vec_clear_88871198(self);
    ts4_mvec_clear_8886FDB8(self->fc);
    q5f2i_tc_clear30(&self->recs);
    ts4_vec3_clear_88870B98(self->f48);
    q5f2i_tc_clear8(&self->pairs);
    ts4_vec50_clear_88871310(self->f2c);
}
