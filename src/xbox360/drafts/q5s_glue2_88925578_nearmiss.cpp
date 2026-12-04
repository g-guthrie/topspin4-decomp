/* nearmiss: 23 off, all saved-register numbering (target r31=obj r30=it r29=span r28=self; candidate r31=it r30=obj r29=self r28=span); code shape is identical. LTCG /Oc + pool primer. Tried: result variable vs early returns, find-then-act, C++ member (inline and real ?remove@ symbol), perm_auto (114 candidates). Sister 0x889254C8 matched in q5s_glue2_cur_release.cpp. Odds improve with an RA1 weight rule for this four-value pattern. */
struct TS4GlueCurObj;
struct TS4GlueValue16 { TS4GlueCurObj *obj; unsigned int words[3]; };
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
extern "C" bool ts4_glue_remove_obj_88925578(TS4GlueCurOwner *self, TS4GlueCurObj *obj)
{
    TS4GlueValueSpan16 *span = self->span;
    bool removed = false;
    if (span) {
        TS4GlueValue16 *it = self->cur ? span->begin + 1 : span->begin;
        TS4GlueValue16 *end = span->end;
        for (; it != end; ++it) {
            if (obj == it->obj) {
                TS4GlueValue16It pos;
                obj->f50 = 0;
                obj->shutdown();
                obj->destroy(1);
                pos.p = it;
                ts4_erase_value16_from_span(span, pos);
                self->count--;
                removed = true;
                break;
            }
        }
    }
    return removed;
}
