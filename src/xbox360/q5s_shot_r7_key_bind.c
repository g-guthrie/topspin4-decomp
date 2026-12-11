/*
 * Shot (q5s shot r7): resolve three record keys into 0xA0-byte record pointers.
 */
#include "include/ts4/ts4.h"

void *ts4_relarrA0_find_key_8826CC60(Ts4RelArray *self, const unsigned int *key);

typedef struct Q5sR7KeyTriple {
    unsigned int pad_00;
    unsigned int key[3]; /* +0x04 */
} Q5sR7KeyTriple;

typedef struct Q5sR7KeyBound {
    char pad_00[0x8];
    void *rec[3]; /* +0x08 */
} Q5sR7KeyBound;

/* Swing_DLL.xex 0x886707C8: rec[0] = find(key[0]); rec[1..2] = key ? find(key) : 0 in ctx+0x108. */
void ts4_shot_bind_key_records_886707C8(Q5sR7KeyBound *out, const Q5sR7KeyTriple *in, char *ctx)
{
    unsigned int k0 = in->key[0];
    unsigned int k1 = in->key[1];
    unsigned int k2 = in->key[2];
    Ts4RelArray *arr = (Ts4RelArray *)(ctx + 0x108);
    out->rec[0] = ts4_relarrA0_find_key_8826CC60(arr, &k0);
    if (k1 != 0)
        out->rec[1] = ts4_relarrA0_find_key_8826CC60(arr, &k1);
    else
        out->rec[1] = 0;
    if (k2 != 0)
        out->rec[2] = ts4_relarrA0_find_key_8826CC60(arr, &k2);
    else
        out->rec[2] = 0;
}
