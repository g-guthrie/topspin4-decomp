/* 0x888CDF68: whether a pad is a guest: the XUSER_INFO_FLAG_GUEST bit of its sign-in info (user index from the pad record, -1 without one),
   or, when the sign-in query fails, whether the pad appears in the online guest configuration list. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5W4PadRec { char pad[0x10]; int id; } Q5W4PadRec;
typedef struct Q5W4ModList Q5W4ModList;
typedef struct Q5W4Engine { char pad[0x234]; Q5W4ModList *modules; } Q5W4Engine;
typedef struct Q5W4SigninInfo { u32 xuid_hi, xuid_lo; u32 flags; u32 state; u32 guest; u32 sponsor; char name[16]; } Q5W4SigninInfo;
typedef struct Q5W4GuestCfg { u32 r0; int participant; } Q5W4GuestCfg;
typedef struct Q5W4GuestList { u32 r0; Q5W4GuestCfg **begin; Q5W4GuestCfg **end; } Q5W4GuestList;
typedef struct Q5W4OnlineState { char pad[0x1c]; Q5W4GuestList *configurations; } Q5W4OnlineState;
extern Q5W4Engine *lbl_88D45B1C;
extern Q5W4OnlineState *g_ts4_online_state;
extern Q5W4PadRec *ts4_pad_record_find_88614938(Q5W4ModList *m, int pad);
extern u32 ts4_xam_signin_info_8857A990(int user, u32 flags, Q5W4SigninInfo *info);

u8 ts4_pad_is_guest_888CDF68(int pad)
{
    Q5W4SigninInfo info;
    u8 found = 0;
    Q5W4PadRec *rec = ts4_pad_record_find_88614938(lbl_88D45B1C->modules, pad);
    if (ts4_xam_signin_info_8857A990(rec ? rec->id : -1, 2, &info) == 0) {
        found = (info.flags & 2) != 0;
    } else {
        Q5W4GuestList *l = g_ts4_online_state->configurations;
        Q5W4GuestCfg **end = l->end;
        Q5W4GuestCfg **it = l->begin;
        for (; it != end; it++) {
            if (pad == (*it)->participant) {
                found = 1;
                break;
            }
        }
    }
    return found;
}
