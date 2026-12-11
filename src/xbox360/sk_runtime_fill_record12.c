/*
 * Ported from the StreamyUnkle fork (PR #11),
 * src/xbox360/matched/runtime_descriptor_init.c.
 *
 * Fills a twelve-word record from register and stack arguments; the fifth
 * argument is not stored and the last word is cleared. Returns the record.
 */
typedef unsigned int u32;

u32 *ts4_runtime_fill_record12_8841F080(u32 *record, u32 a0, u32 a1, u32 a2, u32 ignored,
    u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8, u32 a9, u32 a10)
{
    (void)ignored;
    record[0] = a0;
    record[1] = a1;
    record[2] = a2;
    record[3] = a3;
    record[4] = a4;
    record[5] = a5;
    record[6] = a6;
    record[7] = a7;
    record[8] = a8;
    record[9] = a9;
    record[10] = a10;
    record[11] = 0;
    return record;
}
