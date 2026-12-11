/* Q5S eng r15: forward a word to the service 0x403EAA1C (virtual slot 17); 0 when the service is missing. Plain route. */
typedef unsigned int u32;
struct Q5sEngSvc17 {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16();
    virtual u32 call17(u32 arg);
};
extern "C" Q5sEngSvc17 *ts4_find_service(u32 id);

/* 0x88614770 */
extern "C" u32 ts4_service_403eaa1c_call17_88614770(u32 arg)
{
    u32 r = 0;
    Q5sEngSvc17 *s = ts4_find_service(0x403EAA1C);
    if (s)
        r = s->call17(arg);
    return r;
}
