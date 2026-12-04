/* 0x881D6AF8: word-table element getter, items pointer at +0x10: return items[i].
 * Matches only as a C++ member: as an extern "C" function the lwzx takes (base, index) where the target has
 * (index, base) (the `this` numbering lever, as for Ts4WStr::SetString 0x8819C360). Nothing references the
 * address by name, so the decorated name is the symbol. */
typedef unsigned int u32;
struct Ts4WordTable {
    char pad[0x10];
    u32 *items; /* +0x10 */
    u32 Get(int i);
};
u32 Ts4WordTable::Get(int i)
{
    return items[i];
}
