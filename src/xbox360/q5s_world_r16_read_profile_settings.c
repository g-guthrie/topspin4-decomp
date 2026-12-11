/* 0x888CFE38: read the three title profile settings (ids 0x63E83FFF, 0x63E83FFE, 0x63E83FFD) of a
 * pad's user into a 3000-byte buffer through the size-query form of the read call: the first call
 * (no result block) returns ERROR_INSUFFICIENT_BUFFER (0x7A) with the needed size, a result block
 * of that size is allocated and cleared, the second call fills it, and every setting whose data is
 * 1..1000 bytes is appended to the buffer. Guests are skipped and report success. Returns 1 when at
 * least one setting was copied. Plain route. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
#else
void *memset(void *, int, __SIZE_TYPE__);
void *memcpy(void *, const void *, __SIZE_TYPE__);
#endif

typedef struct Q5sWorldProfRd_Setting {
    char pad_00[0x20];
    u32 size;       /* +0x20 */
    char *data;     /* +0x24 */
} Q5sWorldProfRd_Setting; /* 0x28 */
typedef struct Q5sWorldProfRd_Results {
    u32 count;                          /* +0x00 */
    Q5sWorldProfRd_Setting *settings;   /* +0x04 */
} Q5sWorldProfRd_Results;
typedef struct Q5sWorldProfRd_PadRec {
    char pad_00[0x10];
    u32 user_index; /* +0x10 */
} Q5sWorldProfRd_PadRec;
typedef struct Q5sWorldProfRd_App {
    char pad_000[0x234];
    void *pads;     /* +0x234 */
} Q5sWorldProfRd_App;

extern Q5sWorldProfRd_App *lbl_88D45B1C;
extern void *lbl_88D45B38;
extern u8 ts4_pad_is_guest_888CDF68(u32 pad);
extern Q5sWorldProfRd_PadRec *ts4_pad_record_find_88614938(void *pads, u32 pad);
extern u32 ts4_if_call_seq_fn_88582680_884F1D68(u32 title, u32 user_index, u32 count, const u32 *ids, u32 *size, Q5sWorldProfRd_Results *results, void *overlapped);
extern void *ts4_node_dispatch_with_target_88613268(void *heap, u32 size, u32 align, u32 a, u32 b);
extern void ts4_registry_dispatch_888860A0(void *block);

int ts4_world_read_profile_settings_888CFE38(u32 pad, char *buf)
{
    u32 ids[3];
    u32 size;
    Q5sWorldProfRd_PadRec *rec;
    Q5sWorldProfRd_Results *res;
    u32 user;
    u32 i = 0;
    int ok = 0;
    if (ts4_pad_is_guest_888CDF68(pad))
        return 1;
    memset(buf, 0, 3000);
    size = 0;
    ids[0] = 0x63E83FFF;
    ids[1] = 0x63E83FFE;
    ids[2] = 0x63E83FFD;
    rec = ts4_pad_record_find_88614938(lbl_88D45B1C->pads, pad);
    user = rec ? rec->user_index : (u32)-1;
    if (ts4_if_call_seq_fn_88582680_884F1D68(0, user, 3, ids, &size, 0, 0) == 0x7A && size != 0) {
        res = (Q5sWorldProfRd_Results *)ts4_node_dispatch_with_target_88613268(lbl_88D45B38, size, 1, 0, 0);
        memset(res, 0, size);
        if (ts4_if_call_seq_fn_88582680_884F1D68(0, user, 3, ids, &size, res, 0) == 0) {
            for (; i < 3; i++) {
                Q5sWorldProfRd_Setting *base = res->settings;
                u32 n = base[i].size;
                if (n <= 1000 && n != 0) {
                    memcpy(buf, base[i].data, n);
                    buf += n;
                    ok = 1;
                }
            }
        }
        ts4_registry_dispatch_888860A0(res);
    }
    return ok;
}
