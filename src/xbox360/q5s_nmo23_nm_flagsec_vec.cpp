/*
 * Bit-12 section of the variable-layout flag-section object (see q5s_eng_flag_sections.cpp): a
 * 12-byte vector stored right after the descriptor's fixed size (virtual slot 0 -> desc, +0x0C).
 *   0x881F5BF0: read the vector into *out, or zero it (g_ts4_event_value) when bit 12 is clear
 *   0x881F5C88: store *v into the bit-12 vector slot
 *   0x881F5CF0: pointer to the section after the bit-12 vector (descriptor size + 0x0C if present)
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo23_nm_flagsec_vec.cpp
 *          ts4_flagsec_vec_get_881F5BF0=0x881F5BF0 ts4_flagsec_vec_set_881F5C88=0x881F5C88
 *          ts4_flagsec_after_vec_881F5CF0=0x881F5CF0 --flags /Oc
 *          --context src/xbox360/pp1_pool_primer.c   -> MATCH x3 (ltcg)
 * Shape: the getter needs `__restrict` on out so all three source words load before the stores
 * (without it the copy interleaves: 4 off). Bit tests use the inline bool accessor.
 */
struct Q5sNmo23FsDesc {
    int w00, w04, w08;
    int size;                                    /* +0x0C */
};

struct Q5sNmo23FsV3 {
    float x, y, z;
};

extern "C" const float g_ts4_event_value;

struct Q5sNmo23FsObj {
    virtual Q5sNmo23FsDesc *GetDesc();           /* slot 0 */
    char pad04[0x1c];
    unsigned short flags;                        /* +0x20 */
    bool Bit(int k) const { return ((flags >> k) & 1) != 0; }
};

extern "C" Q5sNmo23FsV3 *ts4_flagsec_vec_get_881F5BF0(Q5sNmo23FsV3 *__restrict out, Q5sNmo23FsObj *o)
{
    if (o->Bit(12)) {
        *out = *(Q5sNmo23FsV3 *)((char *)o + o->GetDesc()->size);
    } else {
        out->x = g_ts4_event_value;
        out->y = g_ts4_event_value;
        out->z = g_ts4_event_value;
    }
    return out;
}

extern "C" void ts4_flagsec_vec_set_881F5C88(Q5sNmo23FsObj *o, const Q5sNmo23FsV3 *v)
{
    *(Q5sNmo23FsV3 *)((char *)o + o->GetDesc()->size) = *v;
}

extern "C" char *ts4_flagsec_after_vec_881F5CF0(Q5sNmo23FsObj *o)
{
    int off = 0;
    if (o->Bit(12))
        off = 0xc;
    return (char *)o + (o->GetDesc()->size + off);
}
