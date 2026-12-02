/* nmo6 2026-12-02: writer struct {start,cur} with inline put helpers, plain p += n cursor (both 10 off, r30 not kept), block-scoped dst+n pointer (25), pointer-returning helpers with a named size (22). */
/* nearmiss: 4 off; target keeps a dead callee-saved r30 = dst+2 across the size() call (std/ld r30, frame 0x70)
 * while every store and the constant return 8 are folded off dst. Blocker: the live-but-dead pointer looks like a
 * cross-module LTCG inline artifact of an unmatched serializer helper (unknown body/signature); no in-TU form
 * reproduces it.
 * Swing_DLL.xex 0x88603F38: WireRec header writer: u16 (kind<<8 | sub), u16 version, u32 vt[1](o) - 8; returns 8.
 * Check: fn_check_ltcg.py <abs> fn_88603F38=0x88603F38 --flags /Oc --context src/xbox360/pp1_pool_primer.c
 * This form: identical except no r30 (frame 0x60). Tried (scratch, q5s round 2): pointer cursor p += 2 (9 off),
 * put16/put32 count helpers static and LTCG-inlined from a context TU, pointer-returning helpers (r30 = dst+4,
 * subf return), mixed pointer+count helpers (r30 = dst+2 but subf/addi return: 4 off), Hdr struct, pack(2),
 * C++ writer member, perm_auto 150 s. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;
typedef struct WireRec WireRec;
typedef struct WireRecVt { void *slot0; u32 (*size)(WireRec *o); } WireRecVt;
struct WireRec { const WireRecVt *vt; u32 f4; u16 version; u8 kind; u8 sub; };
static __inline u32 put16(char *p, u16 v) { *(u16 *)p = v; return 2; }
static __inline u32 put32(char *p, u32 v) { *(u32 *)p = v; return 4; }
u32 fn_88603F38(WireRec *o, char *dst)
{
    u32 n = put16(dst, (u16)((o->kind << 8) | o->sub));
    n += put16(dst + n, o->version);
    n += put32(dst + n, o->vt->size(o) - 8);
    return n;
}
