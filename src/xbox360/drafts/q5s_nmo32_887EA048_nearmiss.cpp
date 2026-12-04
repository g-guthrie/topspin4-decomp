/* q5s nmo32 near miss 0x887EA048 (9 off, pure r29/r30 swap: target keeps zero in r30 and the sret pointer in r29).
 * sret one-word class with ctor; self in r4. Tried member form, C explicit result pointer, key class temp, ok forms. */
typedef unsigned int u32;
typedef unsigned char u8;
struct NmoQs_Hash { u32 v; NmoQs_Hash() : v(0) {} };
struct NmoQs_Ref { u32 node; u32 off; u32 extra; NmoQs_Ref() : node(0), off(0xfffff), extra(0) {} };
struct NmoQs_Out { u32 a; u32 b; NmoQs_Ref ref; };
struct NmoQs_Iface { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual bool Ready(); };
struct NmoQs_Svc { virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual bool Query(u32 *key, NmoQs_Out *out); };
struct NmoQs_Self { char pad[0x1bc]; void *res; char pad1c0[0x1dc - 0x1c0]; NmoQs_Iface iface; };
extern "C" NmoQs_Svc *ts4_find_service(u32 hash);
extern "C" NmoQs_Hash fn_887EA048(NmoQs_Self *self)
{
    NmoQs_Hash r;
    bool ok = self->res != 0 && self->iface.Ready();
    if (ok) {
        NmoQs_Svc *svc = ts4_find_service(0xE2AE8939);
        u32 key = 0x74A8CEBE;
        NmoQs_Out out;
        if (svc->Query(&key, &out))
            r.v = 0x74A8CEBE;
    }
    return r;
}
