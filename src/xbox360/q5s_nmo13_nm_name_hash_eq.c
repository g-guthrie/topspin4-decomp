/* nmo13 2026-12-02: name-hash comparison through a virtual name query (Swing_DLL.xex 0x886113E8).
 *   0x886113E8: ask the object (vtable slot 6, +0x18) to write the name for (a, b) into a 0x800-byte stack buffer,
 *   then report whether ts4_crc32_cstr_seed_88608590(0, name) equals the expected hash.
 * Operand order matters: `crc == hash` gives the target's `subf hash - crc`; the reversed test is 1 off.
 * Route: LTCG /Oc, no context. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo13NhObj { struct Q5sNmo13NhVt *vt; } Q5sNmo13NhObj;
typedef struct Q5sNmo13NhVt {
    void *s[6];
    void (*name)(Q5sNmo13NhObj *self, u32 a, u32 b, char *buf, u32 cap);
} Q5sNmo13NhVt;
extern u32 ts4_crc32_cstr_seed_88608590(int seed, const char *s);

u8 ts4_obj_name_hash_equals_886113E8(Q5sNmo13NhObj *o, u32 a, u32 b, u32 hash)
{
    char buf[0x800];
    o->vt->name(o, a, b, buf, 0x800);
    return ts4_crc32_cstr_seed_88608590(0, buf) == hash;
}
