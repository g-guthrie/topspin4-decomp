/* 889C14F8: reserves room for one or two ids in the owner u32 vector at +0x28
 * (inlined STLport reserve), then appends p->a and, when has_b is set, p->b.
 * Taking the old size from the size() member (not from the locals) keeps the
 * memmove length a fresh subf, as in the target. */
typedef unsigned int u32;
typedef unsigned char u8;
extern "C" {
u32 *ts4_if_call_seq_u32_lbl_88D45B38_88162340(u32 **owner, u32 n);
void *fn_88562DC0(void *dst, const void *src, u32 n);
void ts4_destroy_owned_object(void *obj);
}
struct GlueU32Vec {
    u32 *first; u32 *last; u32 *end;
    int size() const { return last - first; }
    u32 *allocate(u32 n) { return n != 0 ? ts4_if_call_seq_u32_lbl_88D45B38_88162340(&end, n) : 0; }
};
struct GlueIdPair { u32 a; u32 f4; u32 b; bool has_b; };
struct GlueIdOwner { u8 pad[0x28]; GlueU32Vec ids; };
extern "C" void ts4_get_u32_off0_889C12D8(GlueIdOwner *self, const u32 *id);

extern "C" void ts4_glue_add_id_pair_889C14F8(GlueIdOwner *self, GlueIdPair *p)
{
    GlueU32Vec *v = &self->ids;
    u32 n = (p->has_b == 0 ^ 1) + 1;
    u32 *f = v->first;
    if ((u32)(v->end - f) < n) {
        u32 *l = v->last;
        int size = v->size();
        u32 *tmp;
        if (f != 0) {
            tmp = v->allocate(n);
            if (l != f)
                fn_88562DC0(tmp, f, (char *)l - (char *)f);
            ts4_destroy_owned_object(v->first);
        } else {
            tmp = v->allocate(n);
        }
        v->first = tmp;
        v->last = tmp + size;
        v->end = tmp + n;
    }
    ts4_get_u32_off0_889C12D8(self, &p->a);
    if (p->has_b)
        ts4_get_u32_off0_889C12D8(self, &p->b);
}
