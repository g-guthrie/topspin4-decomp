/* nmo30: 0x887CEFD8 - key remap: when *ctx is one of six known keys, map *key 0x26296DD2 -> 0xC1DF4081,
 * 0x9BBF2541 -> 0x51374B6B, anything else -> 0xAAC53E41; otherwise return *fallback unchanged.
 * LTCG, /Oc, no context.
 * Codegen: C++ needed for the hidden result pointer with the stores at each return (4-byte class with a
 * constructor, returned by value). The early `return *fallback` for an unknown ctx puts that path first, and
 * the key test is a `switch` whose case 0xC584932B returns the same code as `default`: the target keeps that
 * dead compare (no branch after it). An if-chain gives the wrong block order. */
typedef unsigned int u32;
struct Q5sNmo30KrRes { u32 v; Q5sNmo30KrRes(u32 x) : v(x) {} };
static __inline int q5s_nmo30_kr_known(u32 k)
{
    return k == 0x82283634 || k == 0x11007792 || k == 0x744098FE || k == 0xE12378C5 || k == 0xB66CD536 ||
           k == 0x239C11DC;
}
extern "C" Q5sNmo30KrRes ts4_key_remap_887CEFD8(u32 *key, u32 *ctx, u32 *fallback)
{
    if (!q5s_nmo30_kr_known(*ctx))
        return Q5sNmo30KrRes(*fallback);
    switch (*key) {
    case 0x26296DD2: return Q5sNmo30KrRes(0xC1DF4081);
    case 0x9BBF2541: return Q5sNmo30KrRes(0x51374B6B);
    case 0xC584932B: return Q5sNmo30KrRes(0xAAC53E41);
    default: return Q5sNmo30KrRes(0xAAC53E41);
    }
}
