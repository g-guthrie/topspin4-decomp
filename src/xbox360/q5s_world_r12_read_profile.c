/* 0x888CFFA8: read three title-specific profile settings (ids 0x63E83FFF, 0x63E83FFE, 0x63E83FFD,
 * binary, 1000 bytes each) of a pad's user into one 3000-byte buffer. Guests are skipped and
 * report success. Returns 1 when the read call returned 0. Plain route. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memset(void *, int, unsigned int);
#pragma intrinsic(memset)
#else
void *memset(void *, int, __SIZE_TYPE__);
#endif

typedef struct Q5sWorldProf_Setting {
    char pad_00[0x10];
    u32 id;         /* +0x10 */
    char pad_14[4];
    u8 type;        /* +0x18 */
    char pad_19[7];
    u32 size;       /* +0x20 */
    char *data;     /* +0x24 */
} Q5sWorldProf_Setting; /* 0x28 */
typedef struct Q5sWorldProf_PadRec {
    char pad_00[0x10];
    u32 user_index; /* +0x10 */
} Q5sWorldProf_PadRec;
typedef struct Q5sWorldProf_App {
    char pad_000[0x234];
    void *pads;     /* +0x234 */
} Q5sWorldProf_App;

extern Q5sWorldProf_App *lbl_88D45B1C;
extern u8 ts4_pad_is_guest_888CDF68(u32 pad);
extern Q5sWorldProf_PadRec *ts4_pad_record_find_88614938(void *pads, u32 pad);
extern int ts4_call_seq_XamUserGetXUID_884F1DD0(u32 user_index, u32 count, Q5sWorldProf_Setting *settings, void *overlapped);

int ts4_world_read_profile_blobs_888CFFA8(u32 pad, char *buf)
{
    Q5sWorldProf_Setting s[3];
    Q5sWorldProf_PadRec *rec;
    int ok = 1;
    if (ts4_pad_is_guest_888CDF68(pad))
        return 1;
    memset(s, 0, sizeof(s));
    s[0].id = 0x63E83FFF;
    s[1].id = 0x63E83FFE;
    s[0].type = 6;
    s[0].size = 0x3e8;
    s[0].data = buf;
    s[1].size = 0x3e8;
    s[2].size = 0x3e8;
    s[1].type = 6;
    s[1].data = buf + 0x3e8;
    s[2].id = 0x63E83FFD;
    s[2].type = 6;
    s[2].data = buf + 0x7d0;
    rec = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, pad);
    if (0 != ts4_call_seq_XamUserGetXUID_884F1DD0(rec ? rec->user_index : (u32)-1, 3, s, 0))
        ok = 0;
    return ok;
}
