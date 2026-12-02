/* q5s glue 0x8894B2D8: when the owner has a slot table (+0x1C), look up the current entry (by the global key) five
 * times and re-key it: 0xA557224B (crc of the second name, +0x54 cleared), 0xA4FA911D (crc of the first name, text
 * at +0x68 reset to lbl_880D4AF4), 0x553E3392 (crc of the first name, +0x50 cleared), then 0xE7D3292A twice (crcs of
 * the third and fourth names). LTCG route with the matched finder as context: the finder keeps r5 intact. */
#ifdef _MSC_VER
extern char *strcpy(char *, const char *);
extern void *memset(void *, int, unsigned int);
#pragma intrinsic(strcpy)
#else
#include <string.h>
#endif
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sGlueSlotEnt {
    u8 pad00[0x44];
    u32 key;          /* +0x44 */
    u8 pad48[4];
    u32 name_crc;     /* +0x4C */
    u8 flag_50;       /* +0x50 */
    u8 pad51[3];
    u32 word_54;      /* +0x54 */
    u8 pad58[0x10];
    char text[0x100]; /* +0x68 */
} Q5sGlueSlotEnt;
typedef struct Q5sGlueSlotOwner { u8 pad00[0x1c]; void *tab; } Q5sGlueSlotOwner;

extern const char lbl_880D4AF4[];
extern Q5sGlueSlotEnt *ts4_find_rel_entry_by_global_key_88945960(Q5sGlueSlotOwner *t);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *text);

void ts4_glue_slot_reset_8894B2D8(Q5sGlueSlotOwner *self, const char *name, const char *first, const char *third,
                                  const char *fourth)
{
    Q5sGlueSlotEnt *e;
    if (!self->tab)
        return;
    e = ts4_find_rel_entry_by_global_key_88945960(self);
    if (e) {
        e->word_54 = 0;
        e->name_crc = ts4_crc32_cstr_seed_88608590(0, first);
        e->key = 0xa557224b;
    }
    e = ts4_find_rel_entry_by_global_key_88945960(self);
    if (e) {
        e->name_crc = ts4_crc32_cstr_seed_88608590(0, name);
        memset(e->text, 0, sizeof(e->text));
        strcpy(e->text, lbl_880D4AF4);
        e->key = 0xa4fa911d;
    }
    e = ts4_find_rel_entry_by_global_key_88945960(self);
    if (e) {
        e->name_crc = ts4_crc32_cstr_seed_88608590(0, name);
        e->flag_50 = 0;
        e->key = 0x553e3392;
    }
    e = ts4_find_rel_entry_by_global_key_88945960(self);
    if (e) {
        e->name_crc = ts4_crc32_cstr_seed_88608590(0, third);
        e->key = 0xe7d3292a;
    }
    e = ts4_find_rel_entry_by_global_key_88945960(self);
    if (e) {
        e->name_crc = ts4_crc32_cstr_seed_88608590(0, fourth);
        e->key = 0xe7d3292a;
    }
}
