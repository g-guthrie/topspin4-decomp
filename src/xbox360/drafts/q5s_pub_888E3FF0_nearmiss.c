/* nmo8 2026-12-02: still 16 off. Tried AF one-word struct ids for the 881AB900 and 88923530 hashes (singly and both; plain, /Oc and LTCG), and Id-typed setup fields (stored by struct-return helper and by .hash stores). Blockers unchanged. */
/* nearmiss: 16 off (plain and LTCG /Oc); concrete blocker: scheduling tie in the null-handle setup (target: lis r9,0xf; lis r10,lbl_88D458F0; li r11,0; lis r4 ... ld r5) and lis/ori grouping of the three hash constants in the tail; function-scope single handle makes it worse (43 off); perm_auto and 720 store-order permutations found nothing better. */
/*
 * pub: King of the Court, in-game preparation (Swing_DLL.xex 0x888E3FF0). Plain route, no flags.
 */
typedef unsigned int u32;
typedef unsigned char u8;

/* 12-byte XData handle; the null handle is {0, 0xFFFFF, 0}. */
typedef struct Q5sPubKotcHandle { u32 a, b, c; } Q5sPubKotcHandle;
/* One-word name hash. */
typedef struct Q5sPubKotcId { u32 hash; } Q5sPubKotcId;

/* Record 0x7E35EE14 of the global hash table: the match set-up King of the Court fills in. */
typedef struct Q5sPubKotcSetup {
    u32 mode_hash;                /* +0x00 888E3FF0 */
    u32 f4;                       /* +0x04 888E3FF0 (database +0x14) */
    char pad08[4];
    u8 fc;                        /* +0x0C 888E3FF0 */
    u8 fd;                        /* +0x0D 888E3FF0 */
    char pad0e[6];
    u32 f14;                      /* +0x14 888E3FF0 (database +0x24) */
    char pad18[0x44];
    u32 f5c;                      /* +0x5C 888E3FF0 */
    char pad60[8];
    u32 f68;                      /* +0x68 888E3FF0 */
} Q5sPubKotcSetup;

/* "GameDB:/GameDB/KingOfTheCourt" object (type hash 0xA329F807). */
typedef struct Q5sPubKotcDb {
    char pad00[0x14];
    u32 f14;                      /* +0x14 888E3FF0 */
    char pad18[0xc];
    u32 f24;                      /* +0x24 888E3FF0 */
} Q5sPubKotcDb;

extern void *lbl_88D458F0;
extern const char lbl_880D9BC8[]; /* "GameDB:/GameDB/KingOfTheCourt" */
extern Q5sPubKotcSetup *ts4_hash_find_881AB900(void *table, u32 hash, Q5sPubKotcHandle h);
extern Q5sPubKotcHandle *ts4_if_set_u32_off0_8862C0E8(Q5sPubKotcHandle *out, const char *path);
extern Q5sPubKotcDb *ts4_glue_handle_resolve_88923530(u32 pool, Q5sPubKotcHandle h, u32 hash);

/* 0x888E3FF0: fill the match set-up record from the King of the Court database object. */
void ts4_king_of_court_prepare_ingame(void)
{
    Q5sPubKotcHandle none;
    Q5sPubKotcHandle h;
    Q5sPubKotcSetup *setup;
    Q5sPubKotcDb *db;
    none.a = 0;
    none.b = 0xFFFFF;
    none.c = 0;
    setup = ts4_hash_find_881AB900(lbl_88D458F0, 0x7E35EE14u, none);
    ts4_if_set_u32_off0_8862C0E8(&h, lbl_880D9BC8);
    db = ts4_glue_handle_resolve_88923530(h.c, h, 0xA329F807u);
    setup->f5c = 0xCD0B222Fu;
    setup->f68 = 0xFB595DB2u;
    setup->f14 = db->f24;
    setup->mode_hash = 0xDA442B95u;
    setup->f4 = db->f14;
    setup->fc = 1;
    setup->fd = 1;
}
