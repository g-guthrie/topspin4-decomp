/* Swing_DLL.xex 0x88888F90: device selector init from its config record. Takes a listener/token (8857A988(1))
 * into +0x40, copies the pad index (+0x1c), clears +0x44/+0x48/+0x4c, copies the config's self-relative name
 * (+0x20) into the 0x200-byte buffer at +0x4d (bounded, always terminated), resets the selector (88887A00),
 * opens the XData node named by the config's self-relative path (+0x30) through node slot 10 (mode 4) into
 * +0x250, and takes a second token into +0x258. Selector layout follows q5f2b_input_device_selector_reset.c.
 * Codegen note: the self-relative string helper is `rel != -1 ? base + rel : empty` (the `==` ternary and the
 * assign-then-override forms change the branch layout). */
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5f2fDsXdOut;
struct Q5f2fDsXdNode {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04(); virtual void v05();
    virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual u32 open(Q5f2fDsXdOut *h, u32 a, int mode);
};
struct Q5f2fDsXdOut { Q5f2fDsXdNode *f0; u32 f4, f8; };
struct Q5f2fRelStr { int rel; };
struct Q5f2fDevSelCfg { char pad[0x1c]; u32 pad_index; Q5f2fRelStr name; char pad24[0xc]; Q5f2fRelStr path; };
struct Q5f2fDevSel {
    char pad[0x1c]; u32 pad_index; u32 device_id; char pad24[0x1c];
    u32 listener; u32 f44; u32 f48; u8 f4c; char name[0x200]; char pad24d[3];
    u32 handle; u32 f254; u32 listener2;
};
extern "C" {
extern const char lbl_880C1320[];
u32 ts4_tailcall_XamNotifyCreateListener_8857A988(int index);
void ts4_device_selector_reset_88887A00(Q5f2fDevSel *s);
Q5f2fDsXdOut *ts4_if_set_u32_off0_8862BE08(Q5f2fDsXdOut *out, const char *name);
}
static __forceinline const char *rel_str(const Q5f2fRelStr *r)
{
    return r->rel != -1 ? (const char *)r + r->rel : lbl_880C1320;
}
extern "C" void ts4_device_selector_init_88888F90(Q5f2fDevSel *self, const Q5f2fDevSelCfg *cfg)
{
    self->listener = ts4_tailcall_XamNotifyCreateListener_8857A988(1);
    self->pad_index = cfg->pad_index;
    self->f4c = 0;
    self->f44 = 0;
    self->f48 = 0;
    {
        const char *s = rel_str(&cfg->name);
        char *d = self->name;
        char *e = d + 0x1ff;
        while (d != e) {
            char c = *s;
            if (c == 0) break;
            *d = c;
            ++d; ++s;
        }
        *d = 0;
    }
    ts4_device_selector_reset_88887A00(self);
    {
        Q5f2fDsXdOut h;
        ts4_if_set_u32_off0_8862BE08(&h, rel_str(&cfg->path));
        self->handle = h.f0->open(&h, h.f4, 4);
    }
    self->listener2 = ts4_tailcall_XamNotifyCreateListener_8857A988(1);
}
