/* Swing_DLL.xex 0x889A0BE8: follows the self-relative pointer at self->+0x24 +0x214 to its record, looks up the
 * record's +0x30 key in the session table (g_ts4_session_context->+0x68, +0x13C0) with
 * ts4_find_entry_by_alt_id_88866C30 and returns the hit's word at +0xA8, or 0.
 * The relative offset goes through an address-taken local copy: that makes the self-relative add write over the
 * offset register (add r9,r9,r11) as in the target (nmo4 2026-12-02). */
typedef struct Q5sBlobRec_Hit { char pad_00[0xa8]; int value; } Q5sBlobRec_Hit;
typedef struct Q5sBlobRec_Rec { char pad_00[0x30]; int key; } Q5sBlobRec_Rec;
typedef struct Q5sBlobRec_Blob { char pad_00[0x214]; int rel; } Q5sBlobRec_Blob;
typedef struct Q5sBlobRec_Obj { char pad_00[0x24]; Q5sBlobRec_Blob *blob; } Q5sBlobRec_Obj;
typedef struct Q5sBlobRec_Sess { char pad_00[0x68]; char *tables; } Q5sBlobRec_Sess;
extern Q5sBlobRec_Sess *g_ts4_session_context;
Q5sBlobRec_Hit *ts4_find_entry_by_alt_id_88866C30(int key, void *table);

int ts4_blob_rec_lookup_value_889A0BE8(Q5sBlobRec_Obj *o)
{
    int result = 0;
    Q5sBlobRec_Rec *r;
    Q5sBlobRec_Hit *h;
    int *rel = &o->blob->rel;
    int off;
    int *poff = &off;
    *poff = *rel;
    r = (Q5sBlobRec_Rec *)((char *)rel + off);
    h = ts4_find_entry_by_alt_id_88866C30(r->key, g_ts4_session_context->tables + 0x13c0);
    if (h)
        result = h->value;
    return result;
}
