/* Swing_DLL.xex 0x887FE218 (0x118, LTCG /Oc): bind the reference under the null 12-byte handle {0, 0xFFFFF, 0} (fn_8892EE88), resolve it (absolute or self-relative, valid flag at +8), store the descriptor entry count in +0xc and the values of its 0x5B6D5CB7, 0xED672092 and 0x14C6C425 entries (ts4_relarr8_find_key_8826C400, no null check) in +0x2c/+0x30/+0x34, then call virtual slot 0x34. Levers: one caller key local passed by pointer to an inline value helper that keeps the found entry in a local (shares the 0x50 stack slot and gives the mr rX,r3 copy); a real C++ virtual call (a C function-pointer slot keeps the +0x34 store before the slot load). */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
#define Q5S_NMO34_R3_INLINE static __forceinline
#else
#define Q5S_NMO34_R3_INLINE static inline
#endif
struct Q5sNmo34R3Handle12 { u32 node, offset, extra; };
struct Q5sNmo34R3Ref { u32 w0; int off; u8 valid; u8 relative; };
struct Q5sNmo34R3Ent { u32 key; u32 value; };
struct Q5sNmo34R3Desc { int rel; int n; };
struct Q5sNmo34R3Self;
struct Q5sNmo34R3Self {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c(); virtual void v10();
    virtual void v14(); virtual void v18(); virtual void v1c(); virtual void v20(); virtual void v24();
    virtual void v28(); virtual void v2c(); virtual void v30(); virtual void loaded();
    u32 w4, w8;
    int count;              /* +0x0c */
    u32 pad10[7];
    u32 f2c, f30, f34;      /* +0x2c */
};
extern "C" void fn_8892EE88(Q5sNmo34R3Ref *ref, Q5sNmo34R3Handle12 h, int flag);
extern "C" Q5sNmo34R3Ent *ts4_relarr8_find_key_8826C400(Q5sNmo34R3Desc *d, const u32 *key);
Q5S_NMO34_R3_INLINE Q5sNmo34R3Desc *q5s_nmo34_r3_get(Q5sNmo34R3Ref *r)
{
    if (r->valid) return r->relative ? (Q5sNmo34R3Desc *)((char *)r - r->off) : (Q5sNmo34R3Desc *)(unsigned long)r->off;
    return 0;
}
Q5S_NMO34_R3_INLINE u32 q5s_nmo34_r3_value(Q5sNmo34R3Desc *d, const u32 *key)
{
    Q5sNmo34R3Ent *e = ts4_relarr8_find_key_8826C400(d, key);
    return e->value;
}
extern "C" void ts4_ref_triple_load_887FE218(Q5sNmo34R3Self *self, Q5sNmo34R3Ref *ref)
{
    Q5sNmo34R3Handle12 h;
    Q5sNmo34R3Desc *d;
    u32 key;
    h.node = 0;
    h.offset = 0xFFFFF;
    h.extra = 0;
    fn_8892EE88(ref, h, 0);
    d = q5s_nmo34_r3_get(ref);
    self->count = d->n;
    key = 0x5B6D5CB7;
    self->f2c = q5s_nmo34_r3_value(d, &key);
    key = 0xED672092;
    self->f30 = q5s_nmo34_r3_value(d, &key);
    key = 0x14C6C425;
    self->f34 = q5s_nmo34_r3_value(d, &key);
    self->loaded();
}
