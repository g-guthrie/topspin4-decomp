/* Swing_DLL.xex animation: sample one tracked bone. Resolves the bone index by name hash on first use,
 * writes its matrix row into the row table (+0x68) and stores the xyz of the pose record's first and
 * third vectors into the two float3 tables (+0x58, +0x48). */
#include "vx1_vector.h"

#ifndef _MSC_VER
#define __forceinline inline
#endif

typedef struct Q5sAnimBpFloat3 { float x, y, z; } Q5sAnimBpFloat3;
typedef struct Q5sAnimBpRec { __vector4 a; __vector4 b; __vector4 c; } Q5sAnimBpRec;
typedef struct Q5sAnimBpBuf { Q5sAnimBpRec *base; } Q5sAnimBpBuf;
typedef struct Q5sAnimBpKey { char pad00[0x0C]; int bone; /* +0x0C, -1 until resolved */ } Q5sAnimBpKey;
typedef struct Q5sAnimBpPose { void *registry; } Q5sAnimBpPose;
typedef struct Q5sAnimBpSkel { char pad00[0x24]; Q5sAnimBpPose *pose; /* +0x24 */ } Q5sAnimBpSkel;
typedef struct Q5sAnimBpOwner {
    char pad00[0x48];
    Q5sAnimBpFloat3 *third;   /* +0x48 */
    char pad4c[0x0C];
    Q5sAnimBpFloat3 *first;   /* +0x58 */
    char pad5c[0x0C];
    __vector4 *rows;          /* +0x68 */
} Q5sAnimBpOwner;

int ts4_anim_find_entry_by_name_hash_88645A68(void *impl, Q5sAnimBpKey *key);
void ts4_get_matrix_row_88645348(Q5sAnimBpSkel *skel, int bone, __vector4 *out, unsigned char flag);
Q5sAnimBpBuf *ts4_call_seq_fn_884025C0_88402FB0(Q5sAnimBpPose *p);

static __forceinline void Q5sAnimBp_Store3(Q5sAnimBpFloat3 *out, __vector4 v)
{
    __stvewx(__vspltw(v, 0), out, 0);
    __stvewx(__vspltw(v, 1), out, 4);
    __stvewx(__vspltw(v, 2), out, 8);
}

static __forceinline Q5sAnimBpRec *Q5sAnimBp_Rec(Q5sAnimBpPose *pose, int bone)
{
    return &ts4_call_seq_fn_884025C0_88402FB0(pose)->base[bone];
}

/* 0x88647080 */
void ts4_anim_bone_pose_sample_88647080(Q5sAnimBpOwner *self, Q5sAnimBpSkel *skel, int slot, Q5sAnimBpKey *key)
{
    Q5sAnimBpFloat3 *third = &self->third[slot];
    Q5sAnimBpFloat3 *first = &self->first[slot];
    __vector4 *row = &self->rows[slot];
    __vector4 a, c;

    if (key->bone == -1)
        key->bone = ts4_anim_find_entry_by_name_hash_88645A68(skel->pose->registry, key);
    ts4_get_matrix_row_88645348(skel, key->bone, row, 1);
    a = Q5sAnimBp_Rec(skel->pose, key->bone)->a;
    c = Q5sAnimBp_Rec(skel->pose, key->bone)->c;
    Q5sAnimBp_Store3(first, a);
    Q5sAnimBp_Store3(third, c);
}
