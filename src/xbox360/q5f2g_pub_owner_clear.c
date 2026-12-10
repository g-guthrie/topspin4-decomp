/* Swing_DLL.xex 0x888F1FE8: clear a publisher record owner. Releases the three blocks at +0x34/+0x38/+0x3C,
 * empties the string vector at +0x18 (12-byte strings: assign-down, destroy the tail), the 8-byte pair
 * vector at +0x24 and the text at +0x44; with full == 1 also empties the 16-byte record vector at +0
 * ({string, u16, u16}), releases +0x40 and clears the byte +0x50. Always clears the byte +0x51.
 * Codegen note: the string and pair vectors are emptied through clear(v) inlines that call
 * erase(v, v->first, v->last); calling erase with self->names.first/last spelled at the call site makes the
 * end load belong to the wrong copy parameter (one extra mr per vector, 62 off). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct Q5f2gPcStr { void *p; u32 a, b; } Q5f2gPcStr;
typedef struct Q5f2gPcRec { Q5f2gPcStr s; u16 a, b; } Q5f2gPcRec;
typedef struct Q5f2gPcPair { u32 a, b; } Q5f2gPcPair;
typedef struct Q5f2gPcStrVec { Q5f2gPcStr *first; Q5f2gPcStr *last; Q5f2gPcStr *end; } Q5f2gPcStrVec;
typedef struct Q5f2gPcRecVec { Q5f2gPcRec *first; Q5f2gPcRec *last; Q5f2gPcRec *end; } Q5f2gPcRecVec;
typedef struct Q5f2gPcPairVec { Q5f2gPcPair *first; Q5f2gPcPair *last; Q5f2gPcPair *end; } Q5f2gPcPairVec;
typedef struct Q5f2gPcText { char *first; char *last; char *end; } Q5f2gPcText;
typedef struct Q5f2gPcOwner { Q5f2gPcRecVec recs; char pc[0xc]; Q5f2gPcStrVec names; Q5f2gPcPairVec pairs; char p30[4]; void *h34, *h38, *h3c, *h40; Q5f2gPcText text; u8 b50, b51; } Q5f2gPcOwner;
extern void ts4_registry_dispatch_888860A0(void *p);
extern Q5f2gPcStr *ts4_string_assign_string_88150600(Q5f2gPcStr *self, const Q5f2gPcStr *other);
extern void ts4_destroy_owned_object(void *p);
void ts4_pub_owner_clear_888F1FE8(Q5f2gPcOwner *self, u8 full);

static __forceinline Q5f2gPcStr *q5f2g_pc_str_copy(Q5f2gPcStr *first, Q5f2gPcStr *last, Q5f2gPcStr *d)
{
    int n = last - first;
    for (; n > 0; --n) { ts4_string_assign_string_88150600(d, first); ++first; ++d; }
    return d;
}
static __forceinline void q5f2g_pc_str_destroy(Q5f2gPcStr *first, Q5f2gPcStr *last)
{
    for (; first != last; ++first) ts4_destroy_owned_object(first->p);
}
static __forceinline void q5f2g_pc_strvec_erase(Q5f2gPcStrVec *v, Q5f2gPcStr *first, Q5f2gPcStr *last)
{
    Q5f2gPcStr *d = q5f2g_pc_str_copy(last, v->last, first);
    q5f2g_pc_str_destroy(d, v->last);
    v->last = d;
}
static __forceinline Q5f2gPcRec *q5f2g_pc_rec_copy(Q5f2gPcRec *first, Q5f2gPcRec *last, Q5f2gPcRec *d)
{
    int n = last - first;
    for (; n > 0; --n) { ts4_string_assign_string_88150600(&d->s, &first->s); d->a = first->a; d->b = first->b; ++first; ++d; }
    return d;
}
static __forceinline void q5f2g_pc_rec_destroy(Q5f2gPcRec *first, Q5f2gPcRec *last)
{
    for (; first != last; ++first) ts4_destroy_owned_object(first->s.p);
}
static __forceinline void q5f2g_pc_recvec_erase(Q5f2gPcRecVec *v, Q5f2gPcRec *first, Q5f2gPcRec *last)
{
    Q5f2gPcRec *d = q5f2g_pc_rec_copy(last, v->last, first);
    q5f2g_pc_rec_destroy(d, v->last);
    v->last = d;
}
static __forceinline Q5f2gPcPair *q5f2g_pc_pair_copy(Q5f2gPcPair *first, Q5f2gPcPair *last, Q5f2gPcPair *d)
{
    int n = last - first;
    for (; n > 0; --n) { *d = *first; ++first; ++d; }
    return d;
}
static __forceinline void q5f2g_pc_pairvec_erase(Q5f2gPcPairVec *v, Q5f2gPcPair *first, Q5f2gPcPair *last)
{
    v->last = q5f2g_pc_pair_copy(last, v->last, first);
}
static __forceinline void q5f2g_pc_text_clear(Q5f2gPcText *t)
{
    if (t->first != t->last) { *t->first = 0; t->last = t->first; }
}
static __forceinline void q5f2g_pc_strvec_clear(Q5f2gPcStrVec *v) { q5f2g_pc_strvec_erase(v, v->first, v->last); }
static __forceinline void q5f2g_pc_pairvec_clear(Q5f2gPcPairVec *v) { q5f2g_pc_pairvec_erase(v, v->first, v->last); }
void ts4_pub_owner_clear_888F1FE8(Q5f2gPcOwner *self, u8 full)
{
    ts4_registry_dispatch_888860A0(self->h34);
    self->h34 = 0;
    ts4_registry_dispatch_888860A0(self->h38);
    self->h38 = 0;
    ts4_registry_dispatch_888860A0(self->h3c);
    self->h3c = 0;
    q5f2g_pc_strvec_clear(&self->names);
    q5f2g_pc_pairvec_clear(&self->pairs);
    q5f2g_pc_text_clear(&self->text);
    if (full == 1) {
        q5f2g_pc_recvec_erase(&self->recs, self->recs.first, self->recs.last);
        ts4_registry_dispatch_888860A0(self->h40);
        self->h40 = 0;
        self->b50 = 0;
    }
    self->b51 = 0;
}
