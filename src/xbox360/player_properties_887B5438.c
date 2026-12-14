/* Swing_DLL.xex 0x887B5438. Read player properties from a variant table.
   PlayerName, Width and Height are required. Apply optional fields only
   when their variant types match. */
typedef unsigned long ts4_word;
typedef ts4_word (*PropertyReader)(ts4_word *, ts4_word);

extern char lbl_880E9210[];
extern char lbl_880E9218[];
extern char lbl_880EE1B4[];
extern char lbl_880EE658[];
extern char lbl_880EE664[];
extern char lbl_880EE670[];
extern char lbl_880EE678[];
extern char lbl_880EE680[];
extern char lbl_880FBA74[];
ts4_word fn_881C6D48();
ts4_word fn_881DA660();
ts4_word fn_881DA880();
ts4_word fn_881DAFA8();
ts4_word fn_881F11D0();
ts4_word fn_881F7A48();
ts4_word fn_88797620();
ts4_word ts4_assign_formatted_text();
ts4_word ts4_call_seq_u32_off0_881C7078();
ts4_word ts4_classify_entry_881C7D08();
void ts4_destroy_owned_object(void *);
void ts4_release_ref_881C70D8(ts4_word *);
ts4_word ts4_str1_init_881DB1A8();
ts4_word ts4_string_assign_string_88150600();
ts4_word ts4_variant_get_bool_881C4A88();
ts4_word ts4_variant_get_int_881C8070();
ts4_word ts4_variant_get_ptr_881C8348();


#define FIELD(type, address, offset) (*(type *)((char *)(address) + (offset)))
#define KIND(value) FIELD(unsigned char, value, 8)
#define READ(value, get) ((KIND(value) & 0x10) ? FIELD(PropertyReader, value, 12)(&(value), 0) : get(&(value)))

ts4_word fn_887B5438(ts4_word player, ts4_word properties)
{
    ts4_word value;
    ts4_word key0, key1, key2, key3, key4, key5, key6, key7, key8;
    ts4_word tmp0, tmp1, tmp2, tmp3, tmp4, tmp5, tmp6, tmp7, tmp8;
    ts4_word text[4];
    ts4_word initial, raw, flags, result;

    initial = fn_881C6D48(fn_881F11D0(player, properties));
    value = initial;
    flags = FIELD(ts4_word, initial, 8);
    FIELD(ts4_word, initial, 8) = (flags & 0xff000001) | (((flags & 0xfffffffe) + 2) & 0xfffffe);

    /* PlayerName */
    key0 = fn_881DAFA8(fn_881DA660(initial), lbl_880EE1B4, 10);
    raw = fn_881F7A48(&tmp0, player, &key0);
    ts4_call_seq_u32_off0_881C7078(&value, raw);
    ts4_release_ref_881C70D8(&tmp0);
    fn_881DA880(key0);
    if (!KIND(value) || (ts4_classify_entry_881C7D08(&value) & 15) != 8)
        goto missing;
    (void)READ(value, ts4_variant_get_ptr_881C8348);
    result = READ(value, ts4_variant_get_ptr_881C8348);
    ts4_assign_formatted_text(text, result);
    ts4_string_assign_string_88150600(player + 100, text);
    ts4_destroy_owned_object((void *)text[0]);

    /* Width */
    ts4_str1_init_881DB1A8(&key1, lbl_880E9210);
    raw = fn_881F7A48(&tmp1, player, &key1);
    ts4_call_seq_u32_off0_881C7078(&value, raw);
    ts4_release_ref_881C70D8(&tmp1);
    fn_881DA880(key1);
    if (!KIND(value) || (ts4_classify_entry_881C7D08(&value) & 15) != 4)
        goto missing;
    (void)READ(value, ts4_variant_get_int_881C8070);
    result = READ(value, ts4_variant_get_int_881C8070);
    FIELD(ts4_word, player, 120) = result;

    /* Height */
    ts4_str1_init_881DB1A8(&key2, lbl_880E9218);
    raw = fn_881F7A48(&tmp2, player, &key2);
    ts4_call_seq_u32_off0_881C7078(&value, raw);
    ts4_release_ref_881C70D8(&tmp2);
    fn_881DA880(key2);
    if (!KIND(value) || (ts4_classify_entry_881C7D08(&value) & 15) != 4)
        goto missing;
    (void)READ(value, ts4_variant_get_int_881C8070);
    result = READ(value, ts4_variant_get_int_881C8070);
    FIELD(ts4_word, player, 124) = result;

    /* FileName */
    ts4_str1_init_881DB1A8(&key3, lbl_880EE658);
    raw = fn_881F7A48(&tmp3, player, &key3);
    ts4_call_seq_u32_off0_881C7078(&value, raw);
    ts4_release_ref_881C70D8(&tmp3);
    fn_881DA880(key3);
    if (KIND(value) && (ts4_classify_entry_881C7D08(&value) & 15) == 8) {
        (void)READ(value, ts4_variant_get_ptr_881C8348);
        result = READ(value, ts4_variant_get_ptr_881C8348);
        ts4_assign_formatted_text(text, result);
        ts4_string_assign_string_88150600(player + 88, text);
        ts4_destroy_owned_object((void *)text[0]);
    }

    /* Fullscreen */
    ts4_str1_init_881DB1A8(&key4, lbl_880EE664);
    raw = fn_881F7A48(&tmp4, player, &key4);
    ts4_call_seq_u32_off0_881C7078(&value, raw);
    ts4_release_ref_881C70D8(&tmp4);
    fn_881DA880(key4);
    if (KIND(value) && (ts4_classify_entry_881C7D08(&value) & 15) == 1) {
        (void)READ(value, ts4_variant_get_bool_881C4A88);
        result = READ(value, ts4_variant_get_bool_881C4A88);
        FIELD(unsigned char, player, 128) = result;
    }

    /* Stretch */
    ts4_str1_init_881DB1A8(&key5, lbl_880EE670);
    raw = fn_881F7A48(&tmp5, player, &key5);
    ts4_call_seq_u32_off0_881C7078(&value, raw);
    ts4_release_ref_881C70D8(&tmp5);
    fn_881DA880(key5);
    if (KIND(value) && (ts4_classify_entry_881C7D08(&value) & 15) == 1) {
        (void)READ(value, ts4_variant_get_bool_881C4A88);
        result = READ(value, ts4_variant_get_bool_881C4A88);
        FIELD(unsigned char, player, 129) = result;
    }

    /* Loop */
    ts4_str1_init_881DB1A8(&key6, lbl_880FBA74);
    raw = fn_881F7A48(&tmp6, player, &key6);
    ts4_call_seq_u32_off0_881C7078(&value, raw);
    ts4_release_ref_881C70D8(&tmp6);
    fn_881DA880(key6);
    if (KIND(value) && (ts4_classify_entry_881C7D08(&value) & 15) == 1) {
        (void)READ(value, ts4_variant_get_bool_881C4A88);
        result = READ(value, ts4_variant_get_bool_881C4A88);
        FIELD(unsigned char, player, 130) = result;
    }

    /* Stream */
    ts4_str1_init_881DB1A8(&key7, lbl_880EE678);
    raw = fn_881F7A48(&tmp7, player, &key7);
    ts4_call_seq_u32_off0_881C7078(&value, raw);
    ts4_release_ref_881C70D8(&tmp7);
    fn_881DA880(key7);
    if (KIND(value) && (ts4_classify_entry_881C7D08(&value) & 15) == 1) {
        (void)READ(value, ts4_variant_get_bool_881C4A88);
        result = READ(value, ts4_variant_get_bool_881C4A88);
        FIELD(unsigned char, player, 131) = result;
    }

    /* Alpha */
    ts4_str1_init_881DB1A8(&key8, lbl_880EE680);
    raw = fn_881F7A48(&tmp8, player, &key8);
    ts4_call_seq_u32_off0_881C7078(&value, raw);
    ts4_release_ref_881C70D8(&tmp8);
    fn_881DA880(key8);
    if (KIND(value) && (ts4_classify_entry_881C7D08(&value) & 15) == 1) {
        (void)READ(value, ts4_variant_get_bool_881C4A88);
        result = READ(value, ts4_variant_get_bool_881C4A88);
        FIELD(unsigned char, player, 132) = result;
    }

    fn_88797620(player);
    ts4_release_ref_881C70D8(&value);
    return 1;

missing:
    ts4_release_ref_881C70D8(&value);
    return 0;
}
