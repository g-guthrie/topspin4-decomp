/*
 * NEAR-MISS draft (q5s_nmo29), 0x887CE090: 3 differing instructions (ltcg, --flags /Oc).
 * Script condition check: event context flags at +0x333..+0x335, owner hash 0xE981B5D1 at +0x1d0,
 * self-relative 16-byte table at +0x33c indexed by p34->f90; count >= 2 and even -> results and
 * out = 0xD9FE3537, name word read through the self-relative table at +0x220.
 * Check: python3 tools/fn_check_ltcg.py src/xbox360/drafts/q5s_nmo29_887CE090_nearmiss.c
 *        fn_887CE090=0x887CE090 --flags /Oc
 * Blocker: in the second table lookup (idx*16 CSE'd from the first) the target has
 * `add r10,r10(load),r9(idx*16)` and `lwzx r11,r11,r4`; ours reverses both. Tried pointer index,
 * explicit n + (load + idx*16), (idx*16 + load), int offset local, u32 offset. Fixed already:
 * res[7] = v & 1 (reuses the clrlwi register), *out stored after the table address is formed.
 * Siblings 0x887CDFD8 (7 off with one pad; first-table mulli/lwz register swap) and 0x887CE148
 * (has the clrrwi truncating copy) are open too; source expression form has no effect on them,
 * only int pads move the count.
 */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo29EvElem { u32 f0; u32 f4; u32 count; u32 fc; } Q5sNmo29EvElem;
typedef struct Q5sNmo29Ev { char pad[0x2c]; char *p2c; char pad2[4]; char *p34; } Q5sNmo29Ev;

void fn_887CE090(u32 *out, Q5sNmo29Ev *ev, u32 *res)
{
    char *c = ev->p2c;
    if (c[0x335] == 0 && c[0x334] == 0 && c[0x333] != 0 && *(u32 *)(c + 0x1d0) == 0xe981b5d1U) {
        int idx = *(int *)(ev->p34 + 0x90);
        char *t = c + 0x33c;
        Q5sNmo29EvElem *b = (Q5sNmo29EvElem *)(t + *(int *)t);
        u32 v = b[idx].count;
        if (v >= 2 && (v & 1) == 0) {
            char *n;
            char *e;
            res[8] = v;
            res[6] = idx;
            res[7] = v & 1;
            n = ev->p2c + 0x220;
            e = (char *)((Q5sNmo29EvElem *)(n + *(int *)n) + idx);
            *out = 0xd9fe3537U;
            res[5] = *(u32 *)(e + *(int *)e);
            return;
        }
    }
    *out = 0;
}
