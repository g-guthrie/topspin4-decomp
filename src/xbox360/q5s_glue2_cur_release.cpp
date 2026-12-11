/* q5s_glue2_cur_release.cpp - release the current object of a span owner (Top Spin 4, Xbox 360).
 * 0x889254C8: if a current object is set: pop the span front (count--), clear its +0x50,
 * optionally shut it down (vtable +0x14) and destroy it (vtable +0, flags 1), clear current.
 * Verified: fn_check_ltcg MATCH, MSVC 16.00.10224 /Oc LTCG, pool primer context. */
struct TS4GlueValue16 { unsigned int words[4]; };
struct TS4GlueValue16It { TS4GlueValue16 *p; };
struct TS4GlueValueSpan16 { TS4GlueValue16 *begin; TS4GlueValue16 *end; };
extern "C" TS4GlueValue16 *ts4_erase_value16_from_span(TS4GlueValueSpan16 *span, TS4GlueValue16It position);
struct TS4GlueCurObj {
    virtual void destroy(int flags);
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void shutdown(); /* slot 5, +0x14 */
    unsigned char pad4[0x4c];
    unsigned int f50;
};
struct TS4GlueCurOwner {
    unsigned int f0;
    TS4GlueValueSpan16 *span; /* +0x4 */
    int count;                /* +0x8 */
    TS4GlueCurObj *cur;       /* +0xC */
};
extern "C" bool ts4_glue_release_current_889254C8(TS4GlueCurOwner *self, bool destroy)
{
    if (self->cur) {
        TS4GlueCurObj *cur;
        if (self->span && self->span->begin != self->span->end) {
            TS4GlueValue16It it;
            it.p = self->span->begin;
            ts4_erase_value16_from_span(self->span, it);
            self->count--;
        }
        cur = self->cur;
        cur->f50 = 0;
        if (destroy) {
            cur->shutdown();
            cur->destroy(1);
        }
        self->cur = 0;
        return true;
    }
    return false;
}
