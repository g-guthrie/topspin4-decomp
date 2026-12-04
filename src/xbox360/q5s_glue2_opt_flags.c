/* q5s_glue2_opt_flags.c - option store writes (Top Spin 4, Xbox 360).
 * 0x889B4418: resolves option lbl_880D1BE8, writes the byte flag into its 1-byte
 * slot (store vtable +0x28), then writes 0x7E79ADCA into option lbl_880D1C28.
 * Verified: fn_check_ltcg MATCH, MSVC 16.00.10224 /Oc LTCG (--auto-context). */
typedef struct TS4GlueOptStore TS4GlueOptStore;
typedef struct TS4GlueOptRef { TS4GlueOptStore *store; unsigned int id; unsigned int extra; } TS4GlueOptRef;
typedef struct TS4GlueOptStoreVt { void *s[10]; void *(*slot)(TS4GlueOptStore *, TS4GlueOptRef *, unsigned int, unsigned int); } TS4GlueOptStoreVt;
struct TS4GlueOptStore { TS4GlueOptStoreVt *vt; };
extern TS4GlueOptRef *ts4_if_set_u32_off0_8862BE08(TS4GlueOptRef *out, const char *name);
extern const char lbl_880D1BE8[];
extern const char lbl_880D1C28[];
void ts4_glue_opt_set_flag_889B4418(unsigned char on)
{
    TS4GlueOptRef r1, r2;
    TS4GlueOptRef *p;
    p = ts4_if_set_u32_off0_8862BE08(&r1, lbl_880D1BE8);
    *(unsigned char *)p->store->vt->slot(p->store, p, p->id, 1) = on;
    p = ts4_if_set_u32_off0_8862BE08(&r2, lbl_880D1C28);
    *(unsigned int *)p->store->vt->slot(p->store, p, p->id, 4) = 0x7E79ADCA;
}
