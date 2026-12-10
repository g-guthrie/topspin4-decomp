/* 0x8861E348: read a module description from a handle source. Three child
 * handles are fetched by key hash from the source's root handle (vslot 10):
 * the kind record (resolved; its relative name string at +0xc selects kind
 * 0/1/2 by comparison with two literals), a raw handle stored at +0x1c, and a
 * second resolved record stored at +0x30. Ends by registering the module. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern "C" int strcmp(const char *, const char *);
#pragma intrinsic(strcmp)
#else
#include <string.h>
#endif

struct Q5f1kHandle { u32 a, b, c; Q5f1kHandle() {} };
struct Q5f1kKey { u32 hash; Q5f1kKey(u32 h) : hash(h) {} };
struct Q5f1kSrc {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9();
    virtual Q5f1kHandle root(); /* slot 10 (+0x28) */
};
struct Q5f1kKind {
    char pad[0xc];
    int name_off; /* +0xc self-relative, -1 = empty */
};
struct Q5f1kModule {
    char pad[0x1c];
    Q5f1kHandle h1c; /* +0x1c */
    Q5f1kSrc *src;   /* +0x28 */
    Q5f1kKind *kind; /* +0x2c */
    void *rec30;     /* +0x30 */
    u32 kind_id;     /* +0x34 */
};

extern "C" char lbl_880C1320[];
extern "C" char lbl_880F75EC[];
extern "C" char lbl_880F75F4[];
extern "C" Q5f1kHandle ts4_handle_forward_88610A48(const Q5f1kHandle &src, const Q5f1kKey &key);
extern "C" void *ts4_glue_handle_resolve_88923530(u32 pool, Q5f1kHandle h, u32 hash);
extern "C" void ts4_module_register_88617788(Q5f1kModule *self, void *arg);

static inline const char *q5f1k_rel_str(const int *p)
{
    return *p != -1 ? (const char *)p + *p : lbl_880C1320;
}

extern "C" void ts4_module_read_8861E348(Q5f1kModule *self, Q5f1kSrc *src, void *arg)
{
    Q5f1kHandle h = ts4_handle_forward_88610A48(src->root(), 0x30ef1572);
    self->kind = 0;
    self->kind = (Q5f1kKind *)ts4_glue_handle_resolve_88923530(h.c, h, 0x9cf8f2c6);
    if (strcmp(q5f1k_rel_str(&self->kind->name_off), lbl_880F75EC) == 0)
        self->kind_id = 0;
    else if (strcmp(q5f1k_rel_str(&self->kind->name_off), lbl_880F75F4) == 0)
        self->kind_id = 1;
    else
        self->kind_id = 2;
    self->src = src;
    Q5f1kHandle h1 = ts4_handle_forward_88610A48(src->root(), 0x09728474);
    self->rec30 = 0;
    self->h1c = h1;
    Q5f1kHandle h2 = ts4_handle_forward_88610A48(src->root(), 0x74387332);
    self->rec30 = ts4_glue_handle_resolve_88923530(h2.c, h2, 0xa9572148);
    ts4_module_register_88617788(self, arg);
}
