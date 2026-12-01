/* nearmiss: 47 off (size 0xd4 vs 0xc4); blocker: target keeps constant 0 in callee-saved r29 (savegprlr_29, frame 0xa0) for h.a/h.c, IsNull-false and return 0; every C/C++ form tried rematerializes li 0 (perm_auto 161 candidates, no gain) */
/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex 0x88868C98): step-table lookup for one object kind.
 * Objects whose hash is 0xF7683059 resolve the table handle named by lbl_880DFD70; the table is read
 * through ts4_keytab_step_lookup_88866A00 (last row whose key <= x, column chosen by `first`). Any other
 * object, or a null handle, gives 0. C++ for the by-value 12-byte handle with its null test.
 */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sR7Handle12 {
    void *a;
    u32 b;
    void *c;
    Q5sR7Handle12() : a(0), b(0xFFFFF), c(0) {}
    bool IsNull() const { return a == 0 || b == 0xFFFFF; }
};
struct Q5sR7KeyTab;
struct Q5sR7HashObj { u32 hash; };

extern "C" {
extern Q5sR7Handle12 ts4_if_set_u32_off0_8862C0E8(const char *name);
extern Q5sR7KeyTab *ts4_glue_handle_resolve_alt_88923458(void *pool, Q5sR7Handle12 h, u32 size);
extern int ts4_keytab_step_lookup_88866A00(Q5sR7KeyTab *t, float x, u8 first);
extern const char lbl_880DFD70[];

static inline Q5sR7Handle12 q5s_r7_table_handle(Q5sR7HashObj *self)
{
    Q5sR7Handle12 h;
    if (self->hash == 0xF7683059u)
        h = ts4_if_set_u32_off0_8862C0E8(lbl_880DFD70);
    return h;
}

/* Swing_DLL.xex 0x88868C98 */
int ts4_rules_keytab_select_88868C98(Q5sR7HashObj *self, float x, u8 first)
{
    Q5sR7Handle12 h = q5s_r7_table_handle(self);
    if (!h.IsNull())
        return ts4_keytab_step_lookup_88866A00(ts4_glue_handle_resolve_alt_88923458(h.c, h, 0xc), x, first);
    return 0;
}
}
