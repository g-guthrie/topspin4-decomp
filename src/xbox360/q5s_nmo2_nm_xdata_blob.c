/* Swing_DLL.xex 0x885F8940..0x885F8F90: XData record readers (slot 3 of the 5-slot record vtables, see
 * q5s_eng_xdata_str.c / q5s_eng_xdata_read.c) for records that start with a length-prefixed blob: a u32 length
 * (+0x10), the blob copied into a new message buffer by ts4_if_call_seq_u32_off0_88604388 (+0x0C), then one u32,
 * one u16 or two u16 fields. Each returns 1 and subtracts the bytes consumed from *rem, or 0 when the input is
 * short or the blob copy fails. Ten copies with the same body exist, one per record type.
 * The two-u16 readers count the remaining bytes in a fresh copy m after the blob call: reading both fields through
 * the address-taken n keeps a dead `stw` of n between them that the target does not have.
 * Route: LTCG (/Oc), context fam3_msg_dtor.cpp + pp1_pool_primer.c (as work/specs/Q5S/q5s_eng_xdata_str.json). */
typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;

extern int ts4_if_call_seq_u32_off0_88604388(const u8 *src, void **out, u32 len, u32 *rem);

/* Field readers (same as the static ones in q5s_eng_xdata_str.c): 0 when fewer bytes remain than needed. */
static int q5s_nmo2_xread_u16(u16 *out, const u8 *p, u32 *n)
{
    if (*n < 2)
        return 0;
    *out = *(const u16 *)p;
    *n -= 2;
    return 1;
}

static int q5s_nmo2_xread_u32(u32 *out, const u8 *p, u32 *n)
{
    if (*n < 4)
        return 0;
    *out = *(const u32 *)p;
    *n -= 4;
    return 1;
}

/* Blob header shared by all four record shapes. */
typedef struct Q5sNmo2XBlob {
    u8 pad0[0xc];
    void *blob;                                    /* +0x0C message buffer, or 0 for an empty blob */
    u32 blob_len;                                  /* +0x10 */
} Q5sNmo2XBlob;

typedef struct Q5sNmo2XBlobU32 { Q5sNmo2XBlob h; u32 f14; } Q5sNmo2XBlobU32;              /* +0x14 u32 */
typedef struct Q5sNmo2XBlobU16 { Q5sNmo2XBlob h; u16 f14; } Q5sNmo2XBlobU16;              /* +0x14 u16 */
typedef struct Q5sNmo2XBlobU16x2 { Q5sNmo2XBlob h; u16 f14; u16 f16; } Q5sNmo2XBlobU16x2; /* +0x14, +0x16 */
typedef struct Q5sNmo2XBlobU16b { Q5sNmo2XBlob h; u16 pad14; u16 f16; } Q5sNmo2XBlobU16b; /* +0x16 u16 */

/* Reads the blob length and the blob; returns the bytes consumed or -1. */
#define Q5S_NMO2_XBLOB_HEAD(self, p, n, used)                                                     \
    if (!q5s_nmo2_xread_u32(&(self)->h.blob_len, p, &n))                                            \
        return 0;                                                                                  \
    p += 4;                                                                                        \
    used = ts4_if_call_seq_u32_off0_88604388(p, &(self)->h.blob, (self)->h.blob_len, &n);          \
    if (used < 0)                                                                                  \
        return 0;                                                                                  \
    p += used;

#define Q5S_NMO2_XBLOB_U32(ADDR)                                                                   \
    u32 ts4_read_record_##ADDR(Q5sNmo2XBlobU32 *self, const u8 *src, u32 *rem)                     \
    {                                                                                              \
        const u8 *p = src;                                                                         \
        u32 n = *rem;                                                                              \
        int used;                                                                                  \
        Q5S_NMO2_XBLOB_HEAD(self, p, n, used)                                                      \
        if (!q5s_nmo2_xread_u32(&self->f14, p, &n))                                                \
            return 0;                                                                              \
        p += 4;                                                                                    \
        *rem -= p - src;                                                                           \
        return 1;                                                                                  \
    }

#define Q5S_NMO2_XBLOB_U16(ADDR, TYPE, FIELD)                                                      \
    u32 ts4_read_record_##ADDR(TYPE *self, const u8 *src, u32 *rem)                                \
    {                                                                                              \
        const u8 *p = src;                                                                         \
        u32 n = *rem;                                                                              \
        int used;                                                                                  \
        Q5S_NMO2_XBLOB_HEAD(self, p, n, used)                                                      \
        if (!q5s_nmo2_xread_u16(&self->FIELD, p, &n))                                              \
            return 0;                                                                              \
        p += 2;                                                                                    \
        *rem -= p - src;                                                                           \
        return 1;                                                                                  \
    }

#define Q5S_NMO2_XBLOB_U16X2(ADDR)                                                                 \
    u32 ts4_read_record_##ADDR(Q5sNmo2XBlobU16x2 *self, const u8 *src, u32 *rem)                   \
    {                                                                                              \
        const u8 *p = src;                                                                         \
        u32 n = *rem;                                                                              \
        int used;                                                                                  \
        Q5S_NMO2_XBLOB_HEAD(self, p, n, used)                                                      \
        { u32 m = n;                                                                                \
        if (!q5s_nmo2_xread_u16(&self->f14, p, &m))                                                \
            return 0;                                                                              \
        p += 2;                                                                                    \
        if (!q5s_nmo2_xread_u16(&self->f16, p, &m))                                                \
            return 0;                                                                              \
        p += 2;                                                                                    \
        *rem -= p - src;                                                                           \
        return 1; }                                                                                \
    }

/* Swing_DLL.xex 0x885F8940, 0x885F8A58: blob, u32. */
Q5S_NMO2_XBLOB_U32(885F8940)
Q5S_NMO2_XBLOB_U32(885F8A58)
/* Swing_DLL.xex 0x885F8AF0, 0x885F8B88: blob, u16 at +0x14. */
Q5S_NMO2_XBLOB_U16(885F8AF0, Q5sNmo2XBlobU16, f14)
Q5S_NMO2_XBLOB_U16(885F8B88, Q5sNmo2XBlobU16, f14)
/* Swing_DLL.xex 0x885F8C20, 0x885F8CD0, 0x885F8D80, 0x885F8E30, 0x885F8EE0: blob, u16, u16. */
Q5S_NMO2_XBLOB_U16X2(885F8C20)
Q5S_NMO2_XBLOB_U16X2(885F8CD0)
Q5S_NMO2_XBLOB_U16X2(885F8D80)
Q5S_NMO2_XBLOB_U16X2(885F8E30)
Q5S_NMO2_XBLOB_U16X2(885F8EE0)
/* Swing_DLL.xex 0x885F8F90: blob, u16 at +0x16. */
Q5S_NMO2_XBLOB_U16(885F8F90, Q5sNmo2XBlobU16b, f16)

/* Blob, u16 (+0x18), u16 (+0x1A), u32 (+0x14). */
typedef struct Q5sNmo2XBlobMix8 {
    Q5sNmo2XBlob h;
    u32 f14;                                       /* +0x14 */
    u16 f18;                                       /* +0x18 */
    u16 f1a;                                       /* +0x1A */
} Q5sNmo2XBlobMix8;

/* Swing_DLL.xex 0x885F91E0: blob, u16, u16, u32. */
u32 ts4_read_record_885F91E0(Q5sNmo2XBlobMix8 *self, const u8 *src, u32 *rem)
{
    const u8 *p = src;
    u32 n = *rem;
    int used;
    Q5S_NMO2_XBLOB_HEAD(self, p, n, used)
    {
        u32 m = n;
        if (!q5s_nmo2_xread_u16(&self->f18, p, &m))
            return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->f1a, p, &m))
            return 0;
        p += 2;
        if (!q5s_nmo2_xread_u32(&self->f14, p, &m))
            return 0;
        p += 4;
        *rem -= p - src;
        return 1;
    }
}

/* Blob, u16 (+0x14), u16 (+0x16), u32 (+0x18), u16 (+0x1C), u16 (+0x1E). */
typedef struct Q5sNmo2XBlobMix12 {
    Q5sNmo2XBlob h;
    u16 f14;                                       /* +0x14 */
    u16 f16;                                       /* +0x16 */
    u32 f18;                                       /* +0x18 */
    u16 f1c;                                       /* +0x1C */
    u16 f1e;                                       /* +0x1E */
} Q5sNmo2XBlobMix12;

/* Swing_DLL.xex 0x885F87B8: blob, u16, u16, u32, u16, u16. */
u32 ts4_read_record_885F87B8(Q5sNmo2XBlobMix12 *self, const u8 *src, u32 *rem)
{
    const u8 *p = src;
    u32 n = *rem;
    int used;
    Q5S_NMO2_XBLOB_HEAD(self, p, n, used)
    {
        u32 m = n;
        if (!q5s_nmo2_xread_u16(&self->f14, p, &m))
            return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->f16, p, &m))
            return 0;
        p += 2;
        if (!q5s_nmo2_xread_u32(&self->f18, p, &m))
            return 0;
        p += 4;
        if (!q5s_nmo2_xread_u16(&self->f1c, p, &m))
            return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->f1e, p, &m))
            return 0;
        p += 2;
        *rem -= p - src;
        return 1;
    }
}

/* Swing_DLL.xex 0x885F9028: blob, u16, u16, u32, u32, then nine u16 words. */
typedef struct Q5sNmo2XBlobMix30 {
    Q5sNmo2XBlob h;
    u16 f14, f16;
    u32 f18, f1c;
    u16 w[9];                                      /* +0x20..+0x30 */
} Q5sNmo2XBlobMix30;

u32 ts4_read_record_885F9028(Q5sNmo2XBlobMix30 *self, const u8 *src, u32 *rem)
{
    const u8 *p = src;
    u32 n = *rem;
    int used;
    Q5S_NMO2_XBLOB_HEAD(self, p, n, used)
    {
        u32 m = n;
        if (!q5s_nmo2_xread_u16(&self->f14, p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->f16, p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u32(&self->f18, p, &m)) return 0;
        p += 4;
        if (!q5s_nmo2_xread_u32(&self->f1c, p, &m)) return 0;
        p += 4;
        if (!q5s_nmo2_xread_u16(&self->w[0], p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->w[1], p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->w[2], p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->w[3], p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->w[4], p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->w[5], p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->w[6], p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->w[7], p, &m)) return 0;
        p += 2;
        if (!q5s_nmo2_xread_u16(&self->w[8], p, &m)) return 0;
        p += 2;
        *rem -= p - src;
        return 1;
    }
}

/* Swing_DLL.xex 0x885F8390 (u16, u64, blob length, short string, blob) and 0x885F8460 (seven u64, u16, u16, blob). */
extern int ts4_xread_short_string_886042C8(const u8 *src, void *out, u32 *rem);
typedef unsigned long long u64;
static int q5s_nmo2_xread_u64(u64 *out, const u8 *p, u32 *n)
{
    if (*n < 8)
        return 0;
    *out = *(const u64 *)p;
    *n -= 8;
    return 1;
}

typedef struct Q5sNmo2XStrRec {
    u8 pad0[0xc];
    u16 f0c;
    u8 pad0e[2];
    u64 f10;
    void *blob;          /* +0x18 */
    u8 str[4];           /* +0x1C */
    u32 blob_len;        /* +0x20 */
} Q5sNmo2XStrRec;

u32 ts4_read_record_885F8390(Q5sNmo2XStrRec *self, const u8 *src, u32 *rem)
{
    const u8 *p = src;
    u32 n = *rem;
    int used;
    if (!q5s_nmo2_xread_u16(&self->f0c, p, &n)) return 0;
    p += 2;
    if (!q5s_nmo2_xread_u64(&self->f10, p, &n)) return 0;
    p += 8;
    if (!q5s_nmo2_xread_u32(&self->blob_len, p, &n)) return 0;
    p += 4;
    used = ts4_xread_short_string_886042C8(p, self->str, &n);
    if (used < 0) return 0;
    p += used;
    used = ts4_if_call_seq_u32_off0_88604388(p, &self->blob, self->blob_len, &n);
    if (used < 0) return 0;
    p += used;
    *rem -= p - src;
    return 1;
}

typedef struct Q5sNmo2XArrRec {
    u8 pad0[0x10];
    u64 v[7];            /* +0x10 */
    u32 blob_len;        /* +0x48 */
    void *blob;          /* +0x4C */
    u16 f50;             /* +0x50 */
    u16 f52;             /* +0x52 */
} Q5sNmo2XArrRec;

u32 ts4_read_record_885F8460(Q5sNmo2XArrRec *self, const u8 *src, u32 *rem)
{
    const u8 *p = src;
    u32 n = *rem;
    int used;
    int i;
    for (i = 0; i < 7; i++) {
        if (!q5s_nmo2_xread_u64(&self->v[i], p, &n)) return 0;
        p += 8;
    }
    if (!q5s_nmo2_xread_u16(&self->f52, p, &n)) return 0;
    p += 2;
    if (!q5s_nmo2_xread_u16(&self->f50, p, &n)) return 0;
    p += 2;
    if (!q5s_nmo2_xread_u32(&self->blob_len, p, &n)) return 0;
    p += 4;
    used = ts4_if_call_seq_u32_off0_88604388(p, &self->blob, self->blob_len, &n);
    if (used < 0) return 0;
    p += used;
    *rem -= p - src;
    return 1;
}
