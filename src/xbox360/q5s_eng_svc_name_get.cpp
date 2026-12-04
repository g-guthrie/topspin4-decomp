/* Swing_DLL.xex 0x88611620: asks a service (vtable slot 0x2C) for the record named by a hash and
   returns its name. Type 0x92A82712 holds a self-relative pointer to a self-relative string (empty
   literal when unset); type 0x9EDE2887 is the string itself. Single-exit result keeps 0 in r31. */
typedef unsigned int u32;
typedef unsigned char u8;
struct EngSvcRec { int off; u32 type; };
struct EngSvcOut {
    u32 f0;
    EngSvcRec *rec;
    u32 f8;
    u32 fc;
    u32 f10;
    EngSvcOut() : f8(0), fc(0xFFFFF), f10(0) {}
};
struct EngSvc {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28();
    virtual bool lookup(u32 *name, EngSvcOut *out);
};
extern "C" char lbl_880DFC68[];
extern "C" const char *ts4_svc_name_get_88611620(EngSvc *svc, u32 name)
{
    const char *res = 0;
    EngSvcOut out;
    if (svc->lookup(&name, &out) == 1 && out.rec) {
        EngSvcRec *r = out.rec;
        if (r->type == 0x92A82712u) {
            int *s = (int *)((char *)r + r->off);
            res = (*s != -1) ? (char *)s + *s : lbl_880DFC68;
        } else if (r->type == 0x9EDE2887u)
            res = (char *)r + r->off;
    }
    return res;
}
