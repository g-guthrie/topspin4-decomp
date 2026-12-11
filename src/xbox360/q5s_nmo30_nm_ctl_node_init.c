/* q5s nmo30: 0x887CCA98. Control-node init from a descriptor: copies the descriptor's 0x2a-byte name (in the
 * sub-record at +0x20, name at +0x14) to node +0x330, stores the descriptor id (+0x4) at node +0x228, formats
 * lbl_880EA28C with (label, id, arg) into a 0x200-byte buffer and returns fn_887CC988(node, buf, arg).
 * Keeps the fn_ name: src/xbox360/q5s_nm_887ccb00.cpp calls it as fn_887CCA98.
 * LTCG route, /Oc, context q5s_eng_format_text.c (varargs frame, lever DR). The sub-record address goes in a
 * local (`addi r11,r4,0x20` then `+0x14`) and the id in a local so it is not reloaded after the store. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

typedef struct Q5sNmo30CtlNode {
    char pad0[0x228];
    u32 id;                      /* +0x228 */
    char pad22c[0x104];
    char name[0x2a];             /* +0x330 */
} Q5sNmo30CtlNode;
typedef struct Q5sNmo30CtlSub {
    char pad0[0x14];
    char name[0x2a];             /* +0x14 */
} Q5sNmo30CtlSub;
typedef struct Q5sNmo30CtlDesc {
    const char *label;           /* +0x0 */
    u32 id;                      /* +0x4 */
    char pad8[0x18];
    Q5sNmo30CtlSub sub;          /* +0x20 */
} Q5sNmo30CtlDesc;

extern const char lbl_880EA28C[];
extern int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);
extern u8 fn_887CC988(Q5sNmo30CtlNode *node, char *text, void *arg);

u8 fn_887CCA98(Q5sNmo30CtlNode *n, Q5sNmo30CtlDesc *d, void *arg)
{
    char buf[0x200];
    Q5sNmo30CtlSub *sub = &d->sub;
    u32 id;
    memcpy(n->name, sub->name, 0x2a);
    id = d->id;
    n->id = id;
    ts4_format_text(buf, 0x200, lbl_880EA28C, d->label, id, arg);
    return fn_887CC988(n, buf, arg);
}
