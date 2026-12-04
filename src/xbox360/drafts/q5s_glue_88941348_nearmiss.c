/* nearmiss: 33 off (one register); blocker: the second 0x40 memset of each 0x84 key. Target computes its address
 * as a call-local temp (`addi r11,k,0x80; subi r3,r11,0x40`) and stores the weight as 0x80(k); MSVC CSEs k+0x80
 * with the weight store's address, so the temp lives across the call in a saved register (frame 0x90, savegprlr_27
 * against 0x80/_28). Two explicit memsets, inline helpers taking &m[1], m+2 or &weight all give the same code; an
 * index loop over m[2] is merged into one 0x80 memset, a pointer loop is not unrolled. Plain route, /Oc; the
 * literal 0.0f is accepted as g_ts4_event_value. */
/* Swing_DLL.xex 0x88941348: clears every pose set of a self-relative table: both key arrays (two 4x4 blocks zeroed,
 * weight 0) and the bone array (0x80 + 0x40 bytes zeroed per bone). */
#ifdef _MSC_VER
extern void *memset(void *, int, unsigned int);
#else
#include <string.h>
#endif
#ifndef _MSC_VER
#define __forceinline inline
#endif
typedef struct Q5sGluePose_Rel { int off; int cnt; } Q5sGluePose_Rel;
typedef struct Q5sGluePose_Mat { float m[16]; } Q5sGluePose_Mat;
typedef struct Q5sGluePose_Key { Q5sGluePose_Mat m[2]; float weight; } Q5sGluePose_Key;      /* 0x84 */
typedef struct Q5sGluePose_Bone { char xf[0x80]; Q5sGluePose_Mat m; } Q5sGluePose_Bone;      /* 0xC0 */
typedef struct Q5sGluePose_Set {                                                             /* 0x2C */
    Q5sGluePose_Rel bones; int f08;
    Q5sGluePose_Rel keys_a; int f14;
    Q5sGluePose_Rel keys_b; int f20;
    int f24, f28;
} Q5sGluePose_Set;
extern void *ts4_offset_array_end44_88160B30(Q5sGluePose_Rel *h);
extern void *ts4_offset_array_end192_88160A58(Q5sGluePose_Rel *h);

static __inline Q5sGluePose_Key *q5s_glue_pose_keys_begin(Q5sGluePose_Rel *h)
{
    Q5sGluePose_Key *p = 0;
    if (h->off != -1) p = (Q5sGluePose_Key *)((char *)h + h->off);
    return p;
}
static __inline Q5sGluePose_Key *q5s_glue_pose_keys_end(Q5sGluePose_Rel *h)
{
    Q5sGluePose_Key *p = 0;
    if (h->off != -1) p = (Q5sGluePose_Key *)((char *)h + (h->cnt * 0x84 + h->off));
    return p;
}
static __forceinline void q5s_glue_pose_key_clear(Q5sGluePose_Key *k)
{
    memset(&k->m[0], 0, 0x40);
    memset(&k->m[1], 0, 0x40);
    k->weight = 0.0f;
}

void ts4_glue_pose_sets_clear_88941348(Q5sGluePose_Rel *sets)
{
    Q5sGluePose_Set *s = 0;
    Q5sGluePose_Key *k;
    Q5sGluePose_Bone *b;
    if (sets->off != -1) s = (Q5sGluePose_Set *)((char *)sets + sets->off);
    for (; s != (Q5sGluePose_Set *)ts4_offset_array_end44_88160B30(sets); s++) {
        for (k = q5s_glue_pose_keys_begin(&s->keys_b); k != q5s_glue_pose_keys_end(&s->keys_b); k++)
            q5s_glue_pose_key_clear(k);
        for (k = q5s_glue_pose_keys_begin(&s->keys_a); k != q5s_glue_pose_keys_end(&s->keys_a); k++)
            q5s_glue_pose_key_clear(k);
        b = 0;
        if (s->bones.off != -1) b = (Q5sGluePose_Bone *)((char *)&s->bones + s->bones.off);
        for (; b != (Q5sGluePose_Bone *)ts4_offset_array_end192_88160A58(&s->bones); b++) {
            memset(b->xf, 0, 0x80);
            memset(&b->m, 0, 0x40);
        }
    }
}
