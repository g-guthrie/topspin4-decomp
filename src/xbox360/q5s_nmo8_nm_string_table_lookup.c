/* Swing_DLL.xex 0x881C5598 (0x8C). Copies the key string (fn_8818EB10) and normalises the copy
 * (ts4_string_map_chars_8819BA08). Then it looks the copy up in the string table at self+0
 * (ts4_string_table_find_881FBA58) and releases the copy (ts4_call_seq_u32_off0_8819AD80).
 * Returns the found node's value pointer +4, or 0 when the key is absent.
 * Sibling lookups that take the key by value are in src/xbox360/cw8_core_c.c.
 * Match (nmo8 2026-12-02): plain /Oc; LTCG /Oc + pool primer matches as well. */
typedef unsigned int u32;
typedef struct Q5sNmo8StStr { char *p; } Q5sNmo8StStr;
typedef struct Q5sNmo8StNode { u32 key; char *value; } Q5sNmo8StNode;
typedef struct Q5sNmo8StOwner { void *table; } Q5sNmo8StOwner;

extern void fn_8818EB10(Q5sNmo8StStr *out, const Q5sNmo8StStr *src);
extern void ts4_string_map_chars_8819BA08(Q5sNmo8StStr *s);
extern Q5sNmo8StNode *ts4_string_table_find_881FBA58(void *table, Q5sNmo8StStr *key, u32 *c, u32 *b, u32 *a);
extern void ts4_call_seq_u32_off0_8819AD80(Q5sNmo8StStr *s);

void *ts4_string_table_lookup_881C5598(Q5sNmo8StOwner *self, const Q5sNmo8StStr *key)
{
    Q5sNmo8StStr s;
    u32 a, b, c;
    Q5sNmo8StNode *n;
    void *r;
    fn_8818EB10(&s, key);
    ts4_string_map_chars_8819BA08(&s);
    n = ts4_string_table_find_881FBA58(self->table, &s, &a, &b, &c);
    if (n == 0) {
        ts4_call_seq_u32_off0_8819AD80(&s);
        return 0;
    }
    r = n->value + 4;
    ts4_call_seq_u32_off0_8819AD80(&s);
    return r;
}
