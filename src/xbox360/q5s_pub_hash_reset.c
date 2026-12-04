/* Q5S pub: hash-table record resets. LTCG route (/Oc). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sPubHandle12 { u32 a, b, c; } Q5sPubHandle12;
typedef struct Q5sPubHashTable Q5sPubHashTable;
typedef struct Q5sPubEngine { char pad[0x27c]; u32 f27c; } Q5sPubEngine;
typedef struct Q5sPubHashKey3 { u32 a, b, c; } Q5sPubHashKey3;
typedef struct Q5sPubHashRec { char pad[0x10]; u32 value; char pad14[4]; u8 flag; } Q5sPubHashRec;
extern Q5sPubHashTable *lbl_88D458F0;
extern Q5sPubEngine *lbl_88D45B1C;
extern Q5sPubHashRec *ts4_hash_find_arg_88180F08(Q5sPubHashTable *table, u32 hash, Q5sPubHashKey3 *key, Q5sPubHandle12 h);

/* Swing_DLL.xex 0x888E7278: look up hash 0xC750E1AC with key {engine+0x27c, v, 1}; if the record's flag is
 * clear set its value to 0xA8A78981, then clear the flag. The value is stored through a pointer taken before
 * the test; a direct field store lets the flag store move above the branch (5 off). */
void ts4_hash_reset_C750E1AC_888E7278(u32 v)
{
    Q5sPubHashKey3 k;
    Q5sPubHandle12 n;
    Q5sPubHashRec *r;
    k.b = v;
    k.c = 1;
    n.a = 0;
    n.b = 0xFFFFF;
    n.c = 0;
    k.a = lbl_88D45B1C->f27c;
    r = ts4_hash_find_arg_88180F08(lbl_88D458F0, 0xC750E1ACu, &k, n);
    {
        u32 *pv = &r->value;
        if (!r->flag)
            *pv = 0xA8A78981u;
        r->flag = 0;
    }
}
