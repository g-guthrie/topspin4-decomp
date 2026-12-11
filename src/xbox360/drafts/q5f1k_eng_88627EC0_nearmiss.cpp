/* nearmiss: 1 instruction short (77 shifted, perm not run: C++); frame slots and all else agree. Target reloads the name hash through a pointer at the join (addi r10,r1,0x54; lwz r4,0(r10)) where this source forwards it per branch (lwz r4,0x54(r1) / mr r4,r3). Tried: Hash* out-param helper, two-return helper, by-value POD/non-POD return, const-ref compare helper. */
/* 0x88627EC0: read a module reference node from a data handle (by value).
 * Child 0x290C4DBF names the module: its id is the stored 32-bit hash, or the
 * crc32 of its string when the registry runs in string mode or the value is a
 * plain string (type 4); unless it is the registry's null id, the module is
 * registered. Child 0x6F12B30C is a bool stored at +8 (default 1). Child
 * 0xC0A7B31A is an id looked up in the id registry and stored at +0xc, with
 * the registry default as fallback. Ends with the common finish step. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5f1kMrVal;
struct Q5f1kMrObj {
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual int type(Q5f1kMrVal *v, u32 id);                     /* slot 17 (+0x44) */
    virtual void s18(); virtual void s19();
    virtual const char *str(Q5f1kMrVal *v, u32 id, int mode);    /* slot 20 (+0x50) */
};
struct Q5f1kMrHandle { u32 a, b, c; };
struct Q5f1kMrKey { u32 hash; Q5f1kMrKey(u32 h) : hash(h) {} };
struct Q5f1kMrHash { u32 v; };
struct Q5f1kMrVal {
    Q5f1kMrObj *obj;
    u32 id;
    u32 x;
    Q5f1kMrVal() {}
    u8 is_null() const
    {
        return obj == 0 || id == 0xFFFFF;
    }
};
struct Q5f1kMrRegistry {
    char pad[0x276];
    u8 string_mode; /* +0x276 */
    char pad277[5];
    u32 null_id;    /* +0x27c */
};
struct Q5f1kMrNode {
    char pad[8];
    u8 flag8;   /* +8 */
    void *recc; /* +0xc */
};

extern "C" Q5f1kMrRegistry *lbl_88D45B1C;
extern "C" void *lbl_88D45B38;
extern "C" Q5f1kMrVal ts4_handle_forward_88150770(const Q5f1kMrHandle &src, const Q5f1kMrKey &key);
extern "C" void ts4_xdata_get_u32_88169350(Q5f1kMrHash *out, Q5f1kMrVal *v);
extern "C" bool ts4_gp0_xdata_get_bool_88163C60(Q5f1kMrVal *v);
extern "C" u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern "C" void ts4_module_register_88617788(Q5f1kMrNode *self, u32 id);
extern "C" void *ts4_id_registry_find_88618998(void *reg, u32 id);
extern "C" void *ts4_if_call_seq_fn_88883CD0_8860D250(void *reg);
extern "C" void ts4_if_call_seq_fn_881B9148_88625E48(Q5f1kMrNode *self);

static inline Q5f1kMrHash q5f1k_mr_name_hash(Q5f1kMrVal *a)
{
    Q5f1kMrHash out;
    if (lbl_88D45B1C->string_mode && !(a->x == 0 && a->obj->type(a, a->id) == 4))
        ts4_xdata_get_u32_88169350(&out, a);
    else
        out.v = ts4_crc32_cstr_seed_88608590(0, a->obj->str(a, a->id, 1));
    return out;
}

static inline bool q5f1k_mr_is_null_id(const Q5f1kMrHash &h)
{
    return lbl_88D45B1C->null_id == h.v;
}

extern "C" void ts4_module_ref_read_88627EC0(Q5f1kMrNode *self, Q5f1kMrHandle h)
{
    Q5f1kMrVal a = ts4_handle_forward_88150770(h, 0x290C4DBF);
    if (!a.is_null()) {
        Q5f1kMrHash id = q5f1k_mr_name_hash(&a);
        if (!q5f1k_mr_is_null_id(id))
            ts4_module_register_88617788(self, id.v);
    }
    Q5f1kMrVal b = ts4_handle_forward_88150770(h, 0x6F12B30C);
    self->flag8 = b.id == 0xFFFFF ? true : ts4_gp0_xdata_get_bool_88163C60(&b);
    Q5f1kMrVal c = ts4_handle_forward_88150770(h, 0xC0A7B31A);
    if (!c.is_null()) {
        Q5f1kMrHash id;
        ts4_xdata_get_u32_88169350(&id, &c);
        if (id.v)
            self->recc = ts4_id_registry_find_88618998(lbl_88D45B38, id.v);
        if (!self->recc)
            self->recc = ts4_if_call_seq_fn_88883CD0_8860D250(lbl_88D45B38);
    }
    ts4_if_call_seq_fn_881B9148_88625E48(self);
}
