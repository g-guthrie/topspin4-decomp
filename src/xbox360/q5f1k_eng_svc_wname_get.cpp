/* Q5 F1k: Swing_DLL.xex 0x8861E118 (eng): asks a service (vtable slot 0x2C) for the record named by a hash and
 * returns its text as a wide string by value. Type 0x92A82712 holds a self-relative pointer to a self-relative
 * string (empty literal lbl_880DFC68 when unset); type 0x9EDE2887 is the string itself; anything else gives the
 * default-constructed string. Wide-string sister of ts4_svc_name_get_88611620. */
typedef unsigned int u32;
typedef unsigned short u16;
struct Q5f1kSvcRec { int off; u32 type; };
struct Q5f1kSvcOut {
    u32 f0;
    Q5f1kSvcRec *rec;
    u32 f8;
    u32 fc;
    u32 f10;
    Q5f1kSvcOut() { f8 = 0; f10 = 0; fc = 0xFFFFF; }
};
struct Q5f1kSvc {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28();
    virtual bool lookup(u32 *name, Q5f1kSvcOut *out);
};
struct Q5f1kWStr;
extern "C" char lbl_880DFC68[];
extern "C" void ts4_wstr_ctor_cstr_881AB4F0(Q5f1kWStr *s, const u16 *text);
extern "C" void ts4_pool_str16_ctor_88152DF8(Q5f1kWStr *s);

/* Result class: only the constructors matter (size not evidenced here). */
struct Q5f1kWStr {
    u32 w[4];
    Q5f1kWStr() { ts4_pool_str16_ctor_88152DF8(this); }
    Q5f1kWStr(const u16 *t) { ts4_wstr_ctor_cstr_881AB4F0(this, t); }
};
extern "C" Q5f1kWStr ts4_svc_wname_get_8861E118(Q5f1kSvc *svc, u32 name)
{
    Q5f1kSvcOut o;
    if (svc->lookup(&name, &o) == 1 && o.rec) {
        Q5f1kSvcRec *r = o.rec;
        if (r->type == 0x92A82712u) {
            int *s = (int *)((char *)r + r->off);
            return Q5f1kWStr((const u16 *)(*s != -1 ? (char *)s + *s : lbl_880DFC68));
        }
        if (r->type == 0x9EDE2887u)
            return Q5f1kWStr((const u16 *)((char *)r + r->off));
    }
    return Q5f1kWStr();
}
