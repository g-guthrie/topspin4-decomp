/* Renderer: name-hash exclusion list (function-local static table of four hashes). LTCG route, /Oc.
 * The guard and the table are the target's own local-static symbols, declared at file scope so that the
 * relocations carry the target names (matching-tips, "function-local static names"). */
typedef unsigned int u32;

extern "C" u32 lbl_88D4AB0C;        /* init guard, bit 0 */
extern "C" u32 lbl_88D4AAFC[4];     /* the four excluded name hashes */

/* 0x886F0440: false when the hash is one of 0xAADB73F3, 0x490D3D4C, 0x3CB0EB33, 0xAC2AFB69; true otherwise.
 * Only caller: 0x88713380. */
extern "C" bool ts4_rend_hash_not_excluded_886F0440(u32 hash)
{
    u32 guard = lbl_88D4AB0C;
    if (!(guard & 1)) {
        lbl_88D4AB0C = guard | 1;
        lbl_88D4AAFC[0] = 0xAADB73F3;
        lbl_88D4AAFC[1] = 0x490D3D4C;
        lbl_88D4AAFC[2] = 0x3CB0EB33;
        lbl_88D4AAFC[3] = 0xAC2AFB69;
    }
    bool r = true;
    for (u32 i = 0; i < 4; i++) {
        if (hash == lbl_88D4AAFC[i]) { r = false; break; }
    }
    return r;
}
