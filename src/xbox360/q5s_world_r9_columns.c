/* World subsystem, round 9: map column hashes to slots (plain route). Each of the ten slots starts at -1
 * and receives the index of the entry of `hashes` that carries its hash. */
typedef unsigned int u32; typedef unsigned short u16;
typedef struct Q5sWorldCol_Map { short s[10]; } Q5sWorldCol_Map;
typedef struct Q5sWorldCol { char p0[0x28]; Q5sWorldCol_Map *map; } Q5sWorldCol;
void ts4_world_map_columns_888C34C0(Q5sWorldCol *self, const u32 *hashes, u16 count)
{
    u16 i;
    self->map->s[0] = -1;
    self->map->s[1] = -1;
    self->map->s[2] = -1;
    self->map->s[3] = -1;
    self->map->s[4] = -1;
    self->map->s[5] = -1;
    self->map->s[6] = -1;
    self->map->s[7] = -1;
    self->map->s[8] = -1;
    self->map->s[9] = -1;
    for (i = 0; i < count; i++) {
        switch (hashes[i]) {
        case 0x1CAEBE98u: self->map->s[0] = (short)i; break;
        case 0x82CA2B3Bu: self->map->s[1] = (short)i; break;
        case 0xF5CD1BADu: self->map->s[2] = (short)i; break;
        case 0x6CC44A17u: self->map->s[3] = (short)i; break;
        case 0x72B2BF4Fu: self->map->s[4] = (short)i; break;
        case 0x05B58FD9u: self->map->s[5] = (short)i; break;
        case 0x9BD11A7Au: self->map->s[6] = (short)i; break;
        case 0xECD62AECu: self->map->s[7] = (short)i; break;
        case 0x02D84BC0u: self->map->s[8] = (short)i; break;
        case 0x92675651u: self->map->s[9] = (short)i; break;
        }
    }
}
