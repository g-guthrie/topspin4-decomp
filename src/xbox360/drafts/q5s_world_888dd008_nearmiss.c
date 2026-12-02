/* nearmiss: 1 extra instruction (size 0xf4 vs 0xf0, plain route /Oc); blocker: the temp array pointer is loaded as `lwz r10,0x50(r1); mr r25,r10` where the target has one `lwz r25,0x50(r1)` used both for the loop base and the final free - the compiler splits the lifetime of `arr` in every form tried (arr local before/after the test, tmp.first direct = 20 off with late load, end-pointer form, index form 44 off, key reused as counter, perm_auto 264 candidates best 35). Everything else (kind-pointer induction r31, count in r30, constants) lines up. Possibly C++ vector with destructor. */
/* 0x888DD008: world record filter. Clears the output vector of 0x30-byte records, queries the
 * owner's source (+0x1C) for the records of `key` into a temporary array, then walks that array
 * from the last record to the first and appends each record whose tag (+0x04) is 0xCF7217B7 and
 * whose kind (+0x08) is 0x76250049 or 0x007925F4. Frees the temporary array and returns the number
 * of records collected. Plain route, /Oc (signed divide without the trap). */
typedef unsigned int u32;

typedef struct Q5sWorldCollect_Rec {
    u32 f00;
    u32 tag;    /* +0x04 */
    u32 kind;   /* +0x08 */
    char pad_0c[0x24];
} Q5sWorldCollect_Rec; /* 0x30 */
typedef struct Q5sWorldCollect_Vec { Q5sWorldCollect_Rec *first, *last, *cap; } Q5sWorldCollect_Vec;
typedef struct Q5sWorldCollect_Owner {
    char pad_00[0x1c];
    void *source;   /* +0x1C */
} Q5sWorldCollect_Owner;

extern Q5sWorldCollect_Rec *ts4_rec30_copy_881A9BE8(Q5sWorldCollect_Rec *first, Q5sWorldCollect_Rec *last, Q5sWorldCollect_Rec *dest);
extern u32 ts4_if_call_seq_u32_off4_88871108(void *source, u32 key, Q5sWorldCollect_Vec *out);
extern void ts4_vector_push_back_copy_8817E2E0(Q5sWorldCollect_Vec *v, const Q5sWorldCollect_Rec *item);
extern void ts4_destroy_owned_object(void *p);

/* Swing_DLL.xex 0x888DD008 */
int ts4_world_collect_kind_records_888DD008(Q5sWorldCollect_Owner *self, u32 key, Q5sWorldCollect_Vec *out)
{
    Q5sWorldCollect_Vec tmp;
    Q5sWorldCollect_Rec *arr;
    int count;
    u32 n;
    out->last = ts4_rec30_copy_881A9BE8(out->last, out->last, out->first);
    tmp.first = 0;
    tmp.last = 0;
    tmp.cap = 0;
    n = ts4_if_call_seq_u32_off4_88871108(self->source, key, &tmp);
    arr = tmp.first;
    if (n != 0) {
        u32 *k = &arr[n - 1].kind;
        key = n;
        do {
            if (k[-1] == 0xCF7217B7 && (k[0] == 0x76250049 || k[0] == 0x007925F4))
                ts4_vector_push_back_copy_8817E2E0(out, (Q5sWorldCollect_Rec *)(k - 2));
            k -= 12;
        } while (--key != 0);
    }
    count = (int)(out->last - out->first);
    if (arr)
        ts4_destroy_owned_object(arr);
    return count;
}
