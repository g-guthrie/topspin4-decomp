/* Swing_DLL.xex 0x888E1DD0: read the named u32 (lbl_880DA7B4) and publish a mode to the hash service of
 * lbl_88D45954 (key 0xA40B50BB): the byte entry 0xB01F4F95 gets the text lbl_880CBA07 and the u32 entry
 * 0xFE11D138 gets 0xC8830D19 when the named value is 0xF5BF4F97, 0x35547E77 otherwise.
 * Codegen note: both branches are written in full (the original merges only the last two calls); the four
 * keys are distinct function-level locals (slots 0x54..0x60) and the service cursor is a branch-scoped local
 * (a function-level cursor swaps its slot with the name handle). The value reuses the named-u32 local. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2gPubOut { u32 f0, f4, f8; } Q5f2gPubOut;
extern const char lbl_880DA7B4[];
extern const u8 lbl_880CBA07[];
extern void *lbl_88D45954;
extern void ts4_if_set_u32_off0_8862BE08(Q5f2gPubOut *out, const char *name);
extern void ts4_xdata_get_u32_88169350(u32 *out, Q5f2gPubOut *in);
extern Q5f2gPubOut *ts4_hash_key_888C3B90(Q5f2gPubOut *out, void *h, u32 key);
extern void *ts4_init_range_and_run_service_opt_88164F60(Q5f2gPubOut *out, Q5f2gPubOut *in, u32 *key, u32 count);
extern void *ts4_init_range_and_run_service_opt_88164450(Q5f2gPubOut *out, Q5f2gPubOut *in, u32 *key, u32 count);
extern void ts4_clone_byte_with_object_context(void *wrapper, const u8 *value);
extern u32 ts4_get_u32_off0_8822AFE8(void *obj, u32 *val);

void ts4_pub_apply_named_mode_888E1DD0(void);

void ts4_pub_apply_named_mode_888E1DD0(void)
{
    u32 h, k1, k2, k3, k4;
    Q5f2gPubOut hd, ref;
    ts4_if_set_u32_off0_8862BE08(&ref, lbl_880DA7B4);
    ts4_xdata_get_u32_88169350(&h, &ref);
    if (h == 0xF5BF4F97) {
        Q5f2gPubOut o;
        ts4_hash_key_888C3B90(&hd, lbl_88D45954, 0xA40B50BB);
        k1 = 0xB01F4F95;
        ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&o, &hd, &k1, 0), lbl_880CBA07);
        k2 = 0xFE11D138;
        h = 0xC8830D19;
        ts4_get_u32_off0_8822AFE8(ts4_init_range_and_run_service_opt_88164F60(&o, &hd, &k2, 0), &h);
    } else {
        Q5f2gPubOut o;
        ts4_hash_key_888C3B90(&hd, lbl_88D45954, 0xA40B50BB);
        k3 = 0xB01F4F95;
        ts4_clone_byte_with_object_context(ts4_init_range_and_run_service_opt_88164450(&o, &hd, &k3, 0), lbl_880CBA07);
        k4 = 0xFE11D138;
        h = 0x35547E77;
        ts4_get_u32_off0_8822AFE8(ts4_init_range_and_run_service_opt_88164F60(&o, &hd, &k4, 0), &h);
    }
}
