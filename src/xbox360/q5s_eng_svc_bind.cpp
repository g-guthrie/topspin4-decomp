/* Service binding init (eng subsystem, Q5S r3e7): resolve two records under the handle at +0x38 (0x30EF1572 -> 0x9CF8F2C6,
 * 0x74387332 -> 0xA9572148), pick mode 0/1/2 from the first record's self-relative name, look up the service and keep the
 * 0x09728474 child handle. All keys and handles are function-scope locals (one stack slot each); the second record field
 * is cleared before its forward call. */
typedef unsigned int u32;

struct EngXH { void *o; u32 id; u32 x8; };
struct EngRelRec { char pad[0xc]; int name; };
struct EngSvcBind {
    char pad[0x1c];
    EngXH h1c;
    void *svc;
    EngRelRec *rec;
    void *rec30;
    int mode;
    char src[4];
};

extern "C" EngXH *ts4_if_set_u32_off0_8862C0E8(EngXH *out, void *src);
extern "C" EngXH *ts4_handle_forward_88610A48(EngXH *, EngXH *, u32 *);
extern "C" void *ts4_glue_handle_resolve_88923530(u32 pool, EngXH h, u32 hash);
extern "C" void *ts4_find_service(u32 id);
extern "C" const char lbl_880C1320[];
extern "C" const char lbl_880F75EC[];
extern "C" const char lbl_880F75F4[];
extern "C" int strcmp(const char *, const char *);
#ifdef _MSC_VER
#pragma intrinsic(strcmp)
#endif

static inline const char *eng_rel_cstr(int *rel)
{
    return *rel != -1 ? (const char *)rel + *rel : lbl_880C1320;
}

extern "C" void ts4_svc_bind_init_8862C830(EngSvcBind *self, u32 svc_id)
{
    u32 k1, k2, k3;
    EngXH root, c, a, b;
    ts4_if_set_u32_off0_8862C0E8(&root, self->src);
    k1 = 0x30EF1572;
    ts4_handle_forward_88610A48(&a, &root, &k1);
    self->rec = 0;
    self->rec = (EngRelRec *)ts4_glue_handle_resolve_88923530(a.x8, a, 0x9CF8F2C6);
    k2 = 0x74387332;
    self->rec30 = 0;
    ts4_handle_forward_88610A48(&b, &root, &k2);
    self->rec30 = ts4_glue_handle_resolve_88923530(b.x8, b, 0xA9572148);
    if (strcmp(eng_rel_cstr(&self->rec->name), lbl_880F75EC) == 0)
        self->mode = 0;
    else if (strcmp(eng_rel_cstr(&self->rec->name), lbl_880F75F4) == 0)
        self->mode = 1;
    else
        self->mode = 2;
    self->svc = ts4_find_service(svc_id);
    k3 = 0x09728474;
    ts4_handle_forward_88610A48(&c, &root, &k3);
    self->h1c = c;
}
