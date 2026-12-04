/*
 * glue: XData path of a player record (Swing_DLL.xex 0x8884BF60).
 */
typedef unsigned int u32;

/* Byte string {begin, end, capacity end}; the buffer is owned. */
typedef struct Q5sGlueXpText {
    char *buffer;
    char *end;
    char *cap;
} Q5sGlueXpText;

/* 12-byte XData handle. */
typedef struct Q5sGlueXpHandle { u32 a, b, c; } Q5sGlueXpHandle;

/* Owner of the player table: its XData base path is the string at +0x2C. */
typedef struct Q5sGlueXpOwner {
    char pad00[0x2c];
    Q5sGlueXpText base_path;      /* +0x2C 8884BF60 */
} Q5sGlueXpOwner;

extern int ts4_format_text(char *dst, int size, const char *fmt, ...);
extern Q5sGlueXpText *ts4_bstr_concat_88164000(Q5sGlueXpText *out, const void *left, const char *right);
extern void ts4_if_call_seq_u32_off0_8816D140(Q5sGlueXpText *out, Q5sGlueXpText *from);
extern Q5sGlueXpHandle *ts4_if_set_u32_off0_8862C0E8(Q5sGlueXpHandle *out, const char *path);
extern void ts4_destroy_owned_object(void *owned);
extern const char lbl_880D5854[]; /* "%u" */
extern const char lbl_880E1030[]; /* "/Player[@PlayerCode=\"" */
extern const char lbl_880D35C4[]; /* "\"]" */

/* 0x8884BF60: handle of <base path>/Player[@PlayerCode="<code>"]. */
Q5sGlueXpHandle *ts4_player_xpath_handle_8884BF60(Q5sGlueXpHandle *out, Q5sGlueXpOwner *owner, u32 *code)
{
    char number[0x10];
    Q5sGlueXpText prefix;
    Q5sGlueXpText with_code;
    Q5sGlueXpText closed;
    Q5sGlueXpText path;
    char *text;
    ts4_format_text(number, 0x10, lbl_880D5854, *code);
    ts4_if_call_seq_u32_off0_8816D140(
        &path,
        ts4_bstr_concat_88164000(
            &closed,
            ts4_bstr_concat_88164000(&with_code, ts4_bstr_concat_88164000(&prefix, &owner->base_path, lbl_880E1030),
                                     number),
            lbl_880D35C4));
    text = *(char *volatile *)&path.buffer; /* a real stack load into the saved register (lwz r31; mr r4,r31) */
    ts4_if_set_u32_off0_8862C0E8(out, text);
    ts4_destroy_owned_object(text);
    ts4_destroy_owned_object(closed.buffer);
    ts4_destroy_owned_object(with_code.buffer);
    ts4_destroy_owned_object(prefix.buffer);
    return out;
}
