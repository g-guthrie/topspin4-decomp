/* nearmiss: 7 off (no perm run); the target strength-reduces both `keys + i*16` (r27, base included) and
 * `i*0x40` (r31) in the order init r25,r31,r27 / step r30,r27,r31, and adds (i*0x40, rel) for the second table.
 * This form (explicit slot pointer) gets the key add right but its init/step sits at the source position and
 * the adds are (rel, slot)/(rel, i*0x40). The plain for-loop with accessors gets init/step order right but
 * reduces only `i*16` (li r27,0; add; add: +1 instruction). Proven here: pose2 must be read into a local
 * between the two buffer calls (lwz r11 before mr r22,r3); the +0x14 table needs an inline accessor taking
 * &self->second to keep `addi r25,r28,0x14`; pad locals (0-12) and operand order in the accessors change
 * nothing; an explicit byte-offset variable gives the right step order but (base + at) adds (15 off).
 * LTCG /Oc and plain give the same code. */
/* Animation: sample every tracked bone of a track element (Swing_DLL.xex 0x88648880, 0x114 bytes).
 * For each key of the key list (at most the skeleton's bone count) resolves the bone by name hash on first
 * use, copies its record of the two pose buffers (skeleton +0x24, +0x28; 0x30-byte records) into slot i+1 of
 * the element's two self-relative 0x40-byte tables (+0x0, +0x14), then samples the bone pose. */
typedef unsigned int u32;
typedef struct Q5f1bMat { char b[0x40]; } Q5f1bMat;
typedef struct Q5f1bRec { char b[0x30]; } Q5f1bRec;
typedef struct Q5f1bBuf { Q5f1bRec *base; } Q5f1bBuf;
typedef struct Q5f1bKey { char pad00[0xc]; int bone; } Q5f1bKey;
typedef struct Q5f1bKeyList { int offset; char pad04[0x10]; u32 count; } Q5f1bKeyList;
typedef struct Q5f1bPose { void *registry; } Q5f1bPose;
typedef struct Q5f1bSkel { u32 bones; char pad04[0x20]; Q5f1bPose *pose; Q5f1bPose *pose2; } Q5f1bSkel;
typedef struct Q5f1bRel { int offset; } Q5f1bRel;
typedef struct Q5f1bElem { Q5f1bRel first; char pad04[0x10]; Q5f1bRel second; } Q5f1bElem;

Q5f1bBuf *ts4_call_seq_fn_884027D8_88402FD8(Q5f1bPose *p);
int ts4_anim_find_entry_by_name_hash_88645A68(void *impl, Q5f1bKey *key);
void fn_88420A90(Q5f1bRec *rec, Q5f1bMat *out);
void ts4_anim_bone_pose_sample_88647080(Q5f1bElem *self, Q5f1bSkel *skel, int slot, Q5f1bKey *key);

#ifdef _MSC_VER
#define Q5F1B_INL static __forceinline
#else
#define Q5F1B_INL static inline
#endif
Q5F1B_INL Q5f1bMat *q5f1b_slot(Q5f1bRel *t, u32 i) { return (Q5f1bMat *)((char *)t + t->offset) + i + 1; }

void ts4_anim_track_sample_bones_88648880(Q5f1bElem *self, Q5f1bSkel *skel, Q5f1bKeyList *keys)
{
    u32 bones = skel->bones;
    u32 n = keys->count;
    Q5f1bBuf *a;
    Q5f1bBuf *b;
    Q5f1bPose *p2;
    u32 i;
    if (bones < n)
        n = bones;
    a = ts4_call_seq_fn_884027D8_88402FD8(skel->pose);
    p2 = skel->pose2;
    b = ts4_call_seq_fn_884027D8_88402FD8(p2);
    i = 0;
    if (n != 0) {
        Q5f1bKey *slot = (Q5f1bKey *)keys;
        do {
            Q5f1bKey *key = (Q5f1bKey *)((char *)slot + keys->offset);
            Q5f1bMat *first;
            Q5f1bMat *second;
            if (key->bone == -1)
                key->bone = ts4_anim_find_entry_by_name_hash_88645A68(skel->pose->registry, key);
            first = q5f1b_slot(&self->first, i);
            second = q5f1b_slot(&self->second, i);
            fn_88420A90(&a->base[key->bone], first);
            fn_88420A90(&b->base[key->bone], second);
            ts4_anim_bone_pose_sample_88647080(self, skel, i, key);
            i++;
            slot++;
        } while (i < n);
    }
}
