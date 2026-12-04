/* Swing_DLL.xex glue: resolve a 12-byte resource handle {obj, offset, tag} to pool->base + offset when the
 * resource type hash matches (0x88923530: primary hash +0x30, 0x88923458: alt hash +0x34). Handles whose
 * object kind is 0x80E55C7B are references: vslot +0xC0 gives the target resource, vslot +0xC8 the
 * resolved handle (returned by value, sret). LTCG route, context pp1_pool_primer.c, /Oc. */
typedef unsigned int u32;
struct Ts4Handle12 { u32 a, b, c; };
struct GlueResType { char pad[0x30]; u32 hash; u32 hash_alt; };
struct GlueRes { char pad[8]; GlueResType *type; };
struct GlueRef {
    virtual void s00(); virtual void s01(); virtual void s02(); virtual void s03();
    virtual void s04(); virtual void s05(); virtual void s06(); virtual void s07();
    virtual void s08(); virtual void s09(); virtual void s10(); virtual void s11();
    virtual void s12(); virtual void s13(); virtual void s14(); virtual void s15();
    virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19();
    virtual void s20(); virtual void s21(); virtual void s22(); virtual void s23();
    virtual void s24(); virtual void s25(); virtual void s26(); virtual void s27();
    virtual void s28(); virtual void s29(); virtual void s30(); virtual void s31();
    virtual void s32(); virtual void s33(); virtual void s34(); virtual void s35();
    virtual void s36(); virtual void s37(); virtual void s38(); virtual void s39();
    virtual void s40(); virtual void s41(); virtual void s42(); virtual void s43();
    virtual void s44(); virtual void s45(); virtual void s46(); virtual void s47();
    virtual GlueRes *target(Ts4Handle12 *h);      /* +0xC0 */
    virtual void s49();
    virtual Ts4Handle12 resolve(Ts4Handle12 *h);  /* +0xC8 */
    u32 kind;
};
struct GluePool { char pad[0x24]; char *base; };

extern "C" char *ts4_glue_handle_resolve_88923530(GluePool *pool, Ts4Handle12 h, u32 hash)
{
    GlueRes *res = (GlueRes *)h.a;
    if (res == 0)
        return 0;
    if (((GlueRef *)h.a)->kind == 0x80E55C7B) {
        GlueRef *ref = (GlueRef *)h.a;
        res = ref->target(&h);
        if (res->type->hash == hash) {
            Ts4Handle12 t = ref->resolve(&h);
            return pool->base + t.b;
        }
    }
    if (res->type->hash == hash)
        return pool->base + h.b;
    return 0;
}

extern "C" char *ts4_glue_handle_resolve_alt_88923458(GluePool *pool, Ts4Handle12 h, u32 hash)
{
    GlueRes *res = (GlueRes *)h.a;
    if (res != 0) {
        Ts4Handle12 cur = h;
        if (((GlueRef *)h.a)->kind == 0x80E55C7B) {
            GlueRef *ref = (GlueRef *)h.a;
            res = ref->target(&h);
            cur = ref->resolve(&h);
        }
        if (res->type == 0 || res->type->hash_alt == hash)
            return pool->base + cur.b;
    }
    return 0;
}
