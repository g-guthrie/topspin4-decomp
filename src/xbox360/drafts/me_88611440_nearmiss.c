/* nmo2 2026-12-02: /O1 gets the in-place add (r11) right: 2 off left (target lwz r9 then clrlwi r11,r9; /O1 loads straight into r11). No change on /O1, /Oc or LTCG+pp1 from: bitfield type (low or high 5 bits), entry pointer local, %32, <<27>>27, char/short type, inline get_type helper, table local, C++ member bool Is(int,unsigned) (same 2/3); unsigned type or switch are worse. */
/* 0x88611440: Returns whether the 5-bit type of entry index (16-byte entries at table +0x2c, table at view +4) is 1, 2, 3, 4 or 8. */
/* Near miss (agAH): /Oc, 3 instructions off: the entry address and type word use r9/r8 where the target reuses r11/r9 (register allocation only). */
typedef struct Entry16 { unsigned __int64 key; unsigned int unk8; unsigned int typeBits; } Entry16;
typedef struct EntryTable { char pad[0x2c]; Entry16 *entries; } EntryTable;
typedef struct EntryView { int unk0; EntryTable *table; } EntryView;

unsigned char fn_88611440(EntryView *v, int unused, unsigned int index)
{
    int type = v->table->entries[index].typeBits & 0x1F;
    return type == 1 || type == 2 || type == 3 || type == 4 || type == 8;
}
