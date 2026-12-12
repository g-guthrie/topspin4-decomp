/* 0x886E9A38: constructor of a renderer xdata node that binds a named resource and a list of services.
 * Base initialiser fn_88627EC0 with the 12-byte handle; resolves the record (type hash 0x48FA74A1);
 * forwards the handle under 0x150596F1 (result unused); resolves the record's name (+0x28, self-relative)
 * into +0x1C and runs the node's call sequence; then, when the record lists services (+0x1C self-relative
 * u32 array, count +0x20), reserves the vector at +0x20 and appends every service found by id. */
typedef unsigned int u32;
typedef struct Rm3Triple { u32 a, b, c; } Rm3Triple;
typedef struct Rm3RelArr {
    int rel;                   /* self-relative u32 array, -1 = none */
    u32 count;
} Rm3RelArr;
typedef struct Rm3SvcRecord {
    char pad00[0x1C];
    Rm3RelArr ids;             /* +0x1C service ids */
    char pad24[0x28 - 0x24];
    int name_rel;              /* +0x28 self-relative name, -1 = "" */
} Rm3SvcRecord;
typedef struct Rm3SvcNode {
    char pad00[0x1C];
    u32 res;                   /* +0x1C */
    char vec[0x0C];            /* +0x20 vector of service pointers */
} Rm3SvcNode;

extern char lbl_880C1320[];
extern void *fn_88627EC0(void *object, Rm3Triple value);
extern Rm3SvcRecord *ts4_glue_handle_resolve_88923530(u32 pool, Rm3Triple h, u32 hash);
extern Rm3Triple *ts4_handle_forward_88150770(Rm3Triple *out, Rm3Triple *handle, u32 *type_hash);
extern void ts4_if_set_u32_off0_8862C0E8(void *out, const char *s);
extern u32 ts4_glue_handle_resolve_alt_88923458(u32 owner, Rm3Triple v, u32 size);
extern void ts4_loop_call_seq_u32_off1c_886E8308(Rm3SvcNode *self);
extern void fn_881705B0(void *vec, u32 n);
extern void *ts4_find_service(u32 id);
extern void ts4_u32_vec_push_back_881898E8(void *vec, void *value);

static __inline const char *rm3_rel_str(int *p)
{
    const char *s;
    if (*p != -1)
        s = (char *)p + *p;
    else
        s = lbl_880C1320;
    return s;
}
static __inline u32 *rm3_ids_begin(Rm3RelArr *a)
{
    u32 *p = 0;
    if (a->rel != -1)
        p = (u32 *)((char *)a + a->rel);
    return p;
}
static __inline u32 *rm3_ids_end(Rm3RelArr *a)
{
    u32 *p = 0;
    if (a->rel != -1)
        p = (u32 *)((char *)a + a->rel) + a->count;
    return p;
}

void rm3_xdata_services_ctor_886E9A38(Rm3SvcNode *self, Rm3Triple handle)
{
    u32 key;
    Rm3Triple t;
    Rm3Triple fwd;
    Rm3SvcRecord *rec;
    fn_88627EC0(self, handle);
    rec = ts4_glue_handle_resolve_88923530(handle.c, handle, 0x48FA74A1);
    key = 0x150596F1;
    ts4_handle_forward_88150770(&fwd, &handle, &key);
    ts4_if_set_u32_off0_8862C0E8(&t, rm3_rel_str(&rec->name_rel));
    self->res = ts4_glue_handle_resolve_alt_88923458(t.c, t, 0xC);
    ts4_loop_call_seq_u32_off1c_886E8308(self);
    if (rec->ids.count != 0) {
        u32 *end, *it;
        fn_881705B0(self->vec, rec->ids.count);
        end = rm3_ids_end(&rec->ids);
        for (it = rm3_ids_begin(&rec->ids); end != it; it++) {
            void *svc = ts4_find_service(*it);
            if (svc != 0)
                ts4_u32_vec_push_back_881898E8(self->vec, &svc);
        }
    }
}
