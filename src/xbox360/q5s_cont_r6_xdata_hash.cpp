/* q5s_cont r6: XData string view hash (LTCG route, /Oc). */
typedef unsigned int u32;
struct Ts4XdataRef;
struct Ts4XdataNode {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
    virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08(); virtual void s09();
    virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual const char *get_string(Ts4XdataRef *r, u32 off, int n);
};
struct Ts4XdataRef { Ts4XdataNode *node; u32 offset; u32 extra; };
extern "C" u32 ts4_crc32_cstr_seed_88608590(int a, const char *s);
/* 0x881895D0: *out = crc32 (seed 0) of the string view the handle node returns (vtable slot 20). */
extern "C" void ts4_xdata_read_string_hash_881895D0(u32 *out, Ts4XdataRef r)
{
    *out = ts4_crc32_cstr_seed_88608590(0, r.node->get_string(&r, r.offset, 1));
}
