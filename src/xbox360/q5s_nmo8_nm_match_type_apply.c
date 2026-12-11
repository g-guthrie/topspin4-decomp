/* 0x888E6FF8: apply the match type (CLoadingManager slot 17, mode 2, when the new part is InGame).
 * Read GameDB:/GameDB/MatchSettings/@MatchType (lbl_880D891C) into an XData handle; if the handle is valid
 * and its hash (ts4_xdata_get_u32_88169350) is not 0xFB595DB2, look up entry 0xC750E1AC in the hash table lbl_88D458F0 with
 * key {engine time, 0x1DCA7285 (InGame), 1} and an empty handle, and copy the record's +0x14 into +0x10.
 * Then, when lbl_88D45B0C is set, run the CurrentVenue/@Key users (ts4_loop_call_seq_lbl_880D82D0_888E6DE0).
 * Lever AF: the hash goes as a one-word struct by value; with a plain u32 the `ori r4` and the key address
 * `addi r5` were scheduled the other way round (2 off, src/xbox360/drafts/pr2_near_misses.c). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo8MtTri { u32 a, b, c; } Q5sNmo8MtTri;
typedef struct Q5sNmo8MtHash { u32 value; } Q5sNmo8MtHash;
typedef struct Q5sNmo8MtTable Q5sNmo8MtTable;
typedef struct Q5sNmo8MtRec { u8 pad[0x10]; u32 f10; u32 f14; } Q5sNmo8MtRec;
typedef struct Q5sNmo8MtEngine { u8 pad[0x27c]; u32 f27c; } Q5sNmo8MtEngine;
typedef struct Q5sNmo8MtKey3 { u32 a, b, c; } Q5sNmo8MtKey3;
extern Q5sNmo8MtTable *lbl_88D458F0;
extern Q5sNmo8MtEngine *lbl_88D45B1C;
extern void *lbl_88D45B0C;
extern const char lbl_880D891C[];
extern Q5sNmo8MtRec *ts4_hash_find_arg_88180F08(Q5sNmo8MtTable *table, Q5sNmo8MtHash hash, Q5sNmo8MtKey3 *key,
                                                Q5sNmo8MtTri h);
extern void ts4_if_set_u32_off0_8862BE08(void *out, const void *path);
extern void ts4_xdata_get_u32_88169350(u32 *out, Q5sNmo8MtTri *in);
extern void ts4_loop_call_seq_lbl_880D82D0_888E6DE0(void);

static u8 q5s_mt_handle_is_null(Q5sNmo8MtTri *h, u32 nul)
{
    if (h->a == 0 || h->b == nul)
        return 1;
    return 0;
}

void ts4_match_type_apply_888E6FF8(void)
{
    Q5sNmo8MtTri x;
    u32 nul;
    ts4_if_set_u32_off0_8862BE08(&x, lbl_880D891C);
    nul = 0xFFFFF;
    if (!q5s_mt_handle_is_null(&x, nul)) {
        u32 h;
        ts4_xdata_get_u32_88169350(&h, &x);
        if (h != 0xFB595DB2u) {
            Q5sNmo8MtKey3 k;
            Q5sNmo8MtTri n;
            Q5sNmo8MtRec *r;
            Q5sNmo8MtHash hh;
            n.a = 0;
            n.b = nul;
            n.c = 0;
            k.a = lbl_88D45B1C->f27c;
            k.c = 1;
            k.b = 0x1DCA7285u;
            hh.value = 0xC750E1ACu;
            r = ts4_hash_find_arg_88180F08(lbl_88D458F0, hh, &k, n);
            r->f10 = r->f14;
        }
    }
    if (lbl_88D45B0C != 0)
        ts4_loop_call_seq_lbl_880D82D0_888E6DE0();
}
