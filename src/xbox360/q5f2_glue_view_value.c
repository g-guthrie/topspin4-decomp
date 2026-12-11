/* Swing_DLL.xex 0x88844C68 (glue): value of a view's first active entry. The entry's key (+0x1C) is looked up in
   the record table at self+0x1C; a record of type 0xBC2E7BB8 yields the entry's +0x24 word with kind 1, any other
   type the key itself with kind 2. LTCG route (/Oc): the caller keeps `self` in r6 across the first call. */
typedef unsigned int u32;
typedef struct GlueView { char pad[0x1c]; u32 key; char pad20[4]; u32 value; } GlueView;
typedef struct GlueRec { u32 f0; u32 type; } GlueRec;
typedef struct GlueSelf { char pad[0x1c]; void *table; } GlueSelf;
GlueView *ts4_glue_view_first_active_88841D10(GlueSelf *self);
GlueRec *ts4_find_record_by_key_881AD020(void *table, u32 *key);
void ts4_glue_view_get_value_88844C68(GlueSelf *self, u32 *out_value, u32 *out_kind)
{
    GlueView *v = ts4_glue_view_first_active_88841D10(self);
    u32 key = v->key;
    if (ts4_find_record_by_key_881AD020(self->table, &key)->type == 0xBC2E7BB8u) {
        u32 value = v->value;
        *out_kind = 1;
        *out_value = value;
    } else {
        *out_value = key;
        *out_kind = 2;
    }
}
