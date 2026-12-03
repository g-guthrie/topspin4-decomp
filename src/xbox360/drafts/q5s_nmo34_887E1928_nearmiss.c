/* nmo34 2026-12-03: nearmiss 49 off (mostly cascade). Swing_DLL.xex 0x887E1928 (LTCG /Oc): build a key/value record for the slot
 * (fn_887D93F0) with key 0xD4AE8F2C chosen by the slot byte +0xa9, and publish it.
 * Blocker: the stack frame differs from the first local (target out slot at 0x50, ours 0x54), and the target passes the
 * same 0x50 slot as both r4 and r5; the rest is cascade. Tried: sl1-sl11 (C and C++ forms, struct temp vs scalars,
 * block scoping); none got under 49.
 * Check: TS4_MATCHING_DIR=$PWD/work/matching-b215 python3 tools/fn_check_ltcg.py <this file> ts4_slot_publish_887E1928=0x887E1928 --flags /Oc
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo34SlVec { void *first, *last, *end; } Q5sNmo34SlVec;
typedef struct Q5sNmo34SlInfo { u8 pad0[0xa0]; u32 fa0[4]; u32 fb0; } Q5sNmo34SlInfo;
typedef struct Q5sNmo34SlSlot { Q5sNmo34SlInfo *info; u32 body[1]; } Q5sNmo34SlSlot;
typedef struct Q5sNmo34SlSub { u8 pad0[0x1a]; u8 b1a; } Q5sNmo34SlSub;
typedef struct Q5sNmo34SlNote { u8 pad0[0xa8]; u8 *fa8; } Q5sNmo34SlNote;
extern Q5sNmo34SlNote *g_ts4_tsu_notification_object;
extern void ts4_object_finalize(void *object);
extern void fn_887D93F0(Q5sNmo34SlVec *v, const u32 *key, const u32 *fkey, u8 flag);
extern void fn_887E17A8(void *self, u32 *body, u32 *a0, Q5sNmo34SlVec *v, u32 *b0);
extern void fn_887DA2B8(Q5sNmo34SlVec *v);
void ts4_slot_publish_887E1928(void *self, Q5sNmo34SlSlot *slot, u8 x)
{
    Q5sNmo34SlVec b;
    u32 a, c;
    if (slot == 0) return;
    ts4_object_finalize(slot->body);
    b.first = 0; b.last = 0; b.end = 0;
    a = 0xDF9AAC1B; fn_887D93F0(&b, &a, &slot->info->fb0, 0);
    a = slot->info->pad0[0xa9] ? 0xD4AE8F2C : 0xFF83DCEF; c = 0x96793E47; fn_887D93F0(&b, &c, &a, 1);
    c = x ? 0xC6D73834 : 0xDD4BF7D9; a = 0x37F8E895; fn_887D93F0(&b, &a, &c, 1);
    c = 0x73FCA7F2; fn_887D93F0(&b, &c, (u32 *)(g_ts4_tsu_notification_object->fa8 + 0x10), 1);
    c = g_ts4_tsu_notification_object->fa8[0x1a] ? 0x4DAA7349 : 0xF22E0CBD; a = 0x18C05278; fn_887D93F0(&b, &a, &c, 1);
    fn_887E17A8(self, slot->body, slot->info->fa0, &b, &slot->info->fb0);
    fn_887DA2B8(&b);
}
