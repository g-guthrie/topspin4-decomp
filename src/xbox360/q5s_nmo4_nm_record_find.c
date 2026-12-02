/* Swing_DLL.xex 0x8865FD40: find the 0x3C-byte record with this id in the self-relative table of the owner data reached
 * through u->link->owner->data (+0x14), falling back to the table's first record.
 * Matched nmo4 2026-12-02 on the LTCG route (/Oc) with the matched callee ts4_relarr3C_find_key_8826CCD8
 * (q5s_eng_relarr_key_find.c) as context: with the callee in the link the id home store moves ahead of the first load
 * (the plain route and the pool-primer-only LTCG link stay 2 off). */
typedef unsigned char u8;
typedef unsigned int u32;
typedef struct Q5sRecFind_Table { u32 offset; int count; } Q5sRecFind_Table;
typedef struct Q5sRecFind_Data { u8 pad[0x14]; Q5sRecFind_Table table; } Q5sRecFind_Data;
typedef struct Q5sRecFind_Owner { u8 pad[0x6c]; Q5sRecFind_Data *data; } Q5sRecFind_Owner;
typedef struct Q5sRecFind_Link { u8 pad[0x1c]; Q5sRecFind_Owner *owner; } Q5sRecFind_Link;
typedef struct Q5sRecFind_User { u8 pad[0x1c]; Q5sRecFind_Link *link; } Q5sRecFind_User;

extern void *ts4_relarr3C_find_key_8826CCD8(void *table, const u32 *key);

/* Find the record with this id; fall back to the table's first record. */
u8 *ts4_record_find_or_first_8865FD40(Q5sRecFind_User *u, u32 id)
{
    u8 *rec = (u8 *)ts4_relarr3C_find_key_8826CCD8(&u->link->owner->data->table, &id);
    if (rec == 0) {
        Q5sRecFind_Table *t = &u->link->owner->data->table;
        rec = (u8 *)t + t->offset;
    }
    return rec;
}
