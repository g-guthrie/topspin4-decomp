/* q5s glue: read a text value of an XData child and register it under two formatted names
 * (Swing_DLL.xex 0x8883E030). */
typedef unsigned int u32;

struct Q5sGlueCt_Handle;
struct Q5sGlueCt_Node {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual const char *read_text(Q5sGlueCt_Handle *ref, u32 offset, int mode); /* +0x28 */
};
struct Q5sGlueCt_Handle { Q5sGlueCt_Node *node; u32 offset; u32 extra; };

struct Q5sGlueCt_Sink {
    virtual void v00();
    virtual void v04();
    virtual void v08();
    virtual void v0c();
    virtual void v10();
    virtual void v14();
    virtual void v18();
    virtual void v1c();
    virtual void v20();
    virtual void v24();
    virtual void v28();
    virtual void v2c();
    virtual void set_text(u32 *key, const char *text); /* +0x30 */
};
struct Q5sGlueCt_Self { char pad00[0x38]; Q5sGlueCt_Sink *sink; };

extern "C" {
u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *text);
Q5sGlueCt_Handle *ts4_handle_forward_88610A48(Q5sGlueCt_Handle *out, Q5sGlueCt_Handle *in, u32 *key);
Q5sGlueCt_Handle *ts4_handle_forward_88150770(Q5sGlueCt_Handle *out, Q5sGlueCt_Handle *in, u32 *key);
int ts4_format_text(char *dst, int size, const char *fmt, ...);
extern const char lbl_880C1320[]; /* "" */
extern const char lbl_880E1054[]; /* "City" */
extern const char lbl_880E105C[]; /* "%s%s%s" */
}

/* 0x8883E030 */
extern "C" void ts4_glue_register_city_text_8883E030(Q5sGlueCt_Self *self, const char *name, const char *field,
                                                     Q5sGlueCt_Handle *parent)
{
    u32 k_field = ts4_crc32_cstr_seed_88608590(0, field);
    u32 k_group = 0xBC2E7BB8;
    Q5sGlueCt_Handle group;
    Q5sGlueCt_Handle value;
    Q5sGlueCt_Handle *h =
        ts4_handle_forward_88150770(&value, ts4_handle_forward_88610A48(&group, parent, &k_group), &k_field);
    const char *text = h->node->read_text(h, h->offset, 2);
    if (text) {
        const char *prefixes[2];
        const char **p;
        int i;
        prefixes[0] = lbl_880C1320;
        prefixes[1] = lbl_880E1054;
        p = prefixes;
        for (i = 0; i < 2; i++, p++) {
            char buf[0x50];
            u32 key;
            Q5sGlueCt_Sink *sink;
            ts4_format_text(buf, 0x50, lbl_880E105C, *p, name, field);
            sink = self->sink;
            key = ts4_crc32_cstr_seed_88608590(0, buf);
            sink->set_text(&key, text);
        }
    }
}
