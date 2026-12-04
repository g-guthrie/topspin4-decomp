/*
 * q5s_eng_flag_sections: section pointers of a variable-layout object. The object's class descriptor
 * (virtual slot 0) gives the fixed size at +0x0C; optional sections follow, present per bits of the
 * u16 flag word at +0x20 (bit 12: 0x0C bytes, bit 13: 0x24, bit 11: 0x24, bit 14: 0x30).
 *   0x881F5D60: start of the payload after the descriptor size and the bit-12/bit-13 sections
 *   0x881F5DE0: start after all four optional sections (callers read it as float *, 88198888)
 *
 * Codegen note: the target extracts and then tests (srwi 12 / extrwi 3,16 / extrwi 5,16 / extrwi 2,16, each
 * followed by clrlwi 31 + cmplwi). That only comes from an inline bool accessor `((flags >> k) & 1) != 0`
 * (C++ member here); a plain C mask test or C bitfield gives a single rlwinm mask and is 24 instructions off.
 * MATCH (LTCG route, pool primer context).
 */
struct Ts4FlagSecDesc {
    int w00, w04, w08;
    int size;                                    /* +0x0C */
};

struct Ts4FlagSecObj {
    virtual Ts4FlagSecDesc *GetDesc();           /* slot 0 */
    char pad04[0x1c];
    unsigned short flags;                        /* +0x20 */
    bool Bit(int k) const { return ((flags >> k) & 1) != 0; }
};

extern "C" char *ts4_flagsec_payload_881F5D60(Ts4FlagSecObj *o)
{
    int off = 0;
    if (o->Bit(12))
        off = 0xc;
    if (o->Bit(13))
        off += 0x24;
    return (char *)o + (o->GetDesc()->size + off);
}

extern "C" char *ts4_flagsec_tail_881F5DE0(Ts4FlagSecObj *o)
{
    int off = o->GetDesc()->size;
    if (o->Bit(12))
        off += 0xc;
    if (o->Bit(13))
        off += 0x24;
    if (o->Bit(11))
        off += 0x24;
    if (o->Bit(14))
        off += 0x30;
    return (char *)o + off;
}
