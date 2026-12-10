/* Match rules: build the display title of a table entry (Swing_DLL.xex 0x88868D60, 0x118 bytes).
 * Looks the entry up by alternate id; when found the result is <prefix> + <kind label> + <entry name> + <suffix>,
 * where the kind label depends on the entry's +0xc hash (0xf5bf4f97) and the name is the relative string at
 * +0xe8 (empty text when unset). An unknown id gives the default-constructed text. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5f1bText { char *buffer; char *end; char *cap; int pad; } Q5f1bText;
typedef struct Q5f1bEntry { char pad0[0xc]; u32 kind; char pad10[0xd8]; int name_rel; } Q5f1bEntry;

extern Q5f1bEntry *ts4_find_entry_by_alt_id_88866C30(u32 id, u8 *tab);
extern Q5f1bText *ts4_assign_formatted_text(Q5f1bText *t, const char *s);
extern Q5f1bText *ts4_bstr_concat_rev_881640A8(Q5f1bText *out, const char *s, const Q5f1bText *a);
extern Q5f1bText *fn_88163300(Q5f1bText *out, const Q5f1bText *a, const Q5f1bText *b);
extern Q5f1bText *ts4_bstr_concat_88164000(Q5f1bText *out, const Q5f1bText *left, const char *right);
extern void ts4_if_call_seq_u32_off0_8816D140(Q5f1bText *dst, const Q5f1bText *src);
extern void ts4_pool_str8_ctor_8816D1A8(Q5f1bText *t);
extern void ts4_destroy_owned_object(void *owned);
extern const char lbl_880DFC88[];
extern const char lbl_880DFC90[];
extern const char lbl_880DFC98[];
extern const char lbl_880D3BA0[];
extern const char lbl_880C1320[];

Q5f1bText *ts4_rules_entry_title_88868D60(Q5f1bText *out, u32 id, u8 *tab)
{
    Q5f1bEntry *e = ts4_find_entry_by_alt_id_88866C30(id, tab);
    if (e != 0) {
        Q5f1bText kind;
        Q5f1bText name;
        Q5f1bText closed;
        Q5f1bText with_name;
        Q5f1bText with_kind;
        const char *label = lbl_880DFC88;
        int *rel;
        if (e->kind != 0xf5bf4f97)
            label = lbl_880DFC90;
        rel = &e->name_rel;
        ts4_assign_formatted_text(&name, (*rel != -1) ? (const char *)rel + *rel : lbl_880C1320);
        ts4_assign_formatted_text(&kind, label);
        ts4_if_call_seq_u32_off0_8816D140(
            out,
            ts4_bstr_concat_88164000(
                &closed,
                fn_88163300(&with_name, ts4_bstr_concat_rev_881640A8(&with_kind, lbl_880DFC98, &kind), &name),
                lbl_880D3BA0));
        ts4_destroy_owned_object(closed.buffer);
        ts4_destroy_owned_object(with_name.buffer);
        ts4_destroy_owned_object(with_kind.buffer);
        ts4_destroy_owned_object(kind.buffer);
        ts4_destroy_owned_object(name.buffer);
    } else {
        ts4_pool_str8_ctor_8816D1A8(out);
    }
    return out;
}
