/* 0x88611F10: write the 4-byte locale code (e.g. "en\0\0") for the current language kind into out. The kind comes
 * from ts4_map_id_to_slot_88883F38, falling back to the engine's kind hash (+0x2b8) when the registry lacks it.
 * Kinds 0..5 select a code word and return 1; any other kind writes the default code (same word as kind 0) and
 * returns 0. Caller: ts4_locale_dir_88885408. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EngLocGlobals { char pad[0x2b8]; u32 kind_hash; } EngLocGlobals;
extern EngLocGlobals *lbl_88D45B1C;
extern u32 lbl_880E4B40, lbl_880F75B4, lbl_880E4B44, lbl_880E4B48, lbl_880E4B4C, lbl_880E4B50;
extern u32 ts4_map_id_to_slot_88883F38(void);
extern u8 ts4_registry_has_kind_88611E38(u32 kind);
extern u32 ts4_hash_to_kind_8860C128(u32 h);

u8 ts4_locale_code_88611F10(u32 *out)
{
    u8 ok = 1;
    u32 k = ts4_map_id_to_slot_88883F38();
    if (!ts4_registry_has_kind_88611E38(k))
        k = ts4_hash_to_kind_8860C128(lbl_88D45B1C->kind_hash);
    switch (k) {
    case 0: *out = lbl_880E4B40; break;
    case 1: *out = lbl_880F75B4; break;
    case 2: *out = lbl_880E4B44; break;
    case 3: *out = lbl_880E4B48; break;
    case 4: *out = lbl_880E4B4C; break;
    case 5: *out = lbl_880E4B50; break;
    default:
        ok = 0;
        *out = lbl_880E4B40;
        break;
    }
    return ok;
}
