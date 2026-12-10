/* Swing_DLL.xex 0x887FEE60 (0xc0, LTCG /Oc, context cx40_ctx_c.c): drop the current instance at +0x2c through its virtual destructor (slot 2, flag 1), then, when +0x40 and +0x44 are both set, create a new one from the hash of the self-relative descriptor at +0x28+0xc (kind byte [1]), the 12-byte key at +0x34 (passed by value in r4:r5) and +0x44, and re-register it with ts4_anlz_var_store_from_handle_887FEA98. The selector call keeps +0x44 live in r6 across the call because LTCG knows it only clobbers r10/r11. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34RbKey { u32 a; u32 b; u32 c; } Q5sNmo34RbKey;
typedef struct Q5sNmo34RbObj Q5sNmo34RbObj;
typedef struct Q5sNmo34RbObjVt { void *s0; void *s1; void (*destroy)(Q5sNmo34RbObj *o, u32 flags); } Q5sNmo34RbObjVt;
struct Q5sNmo34RbObj { const Q5sNmo34RbObjVt *vt; };
typedef struct Q5sNmo34RbSelf {
    char pad[0x20];
    void *f20;
    u32 f24;
    char *f28;
    Q5sNmo34RbObj *obj;
    u32 f30;
    Q5sNmo34RbKey key;
    u32 f40;
    u32 f44;
} Q5sNmo34RbSelf;
extern u32 *ts4_set_u32_off0_887F7B18(u32 *p, u8 k);
extern Q5sNmo34RbObj *fn_887FEC90(u32 *hash, Q5sNmo34RbKey key, u32 f44);
extern void ts4_anlz_var_store_from_handle_887FEA98(void *f20, char *data, Q5sNmo34RbKey key, u32 f44);
static __inline char *q5s_nmo34_rb_rel(int *p) { return (char *)p + *p; }
void ts4_rebuild_instance_887FEE60(Q5sNmo34RbSelf *self)
{
    if (self->obj) {
        self->obj->vt->destroy(self->obj, 1);
        self->obj = 0;
    }
    if (self->f40 && self->f44) {
        int *r = (int *)(self->f28 + 0xc);
        u32 tmp;
        self->obj = fn_887FEC90(ts4_set_u32_off0_887F7B18(&tmp, q5s_nmo34_rb_rel(r)[1]), self->key, self->f44);
        ts4_anlz_var_store_from_handle_887FEA98(self->f20, q5s_nmo34_rb_rel(r), self->key, self->f44);
    }
}
