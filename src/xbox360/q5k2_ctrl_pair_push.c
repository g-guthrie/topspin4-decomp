/* K2: two-vector push (queued tag hash and queued player index). Swing_DLL.xex 0x886965E0.
 * Each vector is {begin, end, cap} of u32, at object +0x14 (hashes) and +0x20 (players); the
 * matching field layout is the same as struct Gp3RewardCollector in gp3_types.h. Matches LTCG /Oc with the
 * matched realloc-insert callee (me_ts4_vector_realloc_insert_scalar4_88263908.c) as context. */

struct Q5kU32Vec { unsigned int *begin; unsigned int *end; unsigned int *cap; };
struct Q5kPairSelf { unsigned char pad0[0x14]; struct Q5kU32Vec first; struct Q5kU32Vec second; };

void ts4_vector_realloc_insert_88263908(struct Q5kU32Vec *vector, unsigned int *where, const unsigned int *value, int count, int flag);

static void q5k_push_u32(struct Q5kU32Vec *vector, unsigned int value, const unsigned int *ref)
{
    if (vector->end != vector->cap) {
        if (vector->end != 0) {
            *vector->end = value;
        }
        vector->end = vector->end + 1;
    } else {
        ts4_vector_realloc_insert_88263908(vector, vector->end, ref, 1, 1);
    }
}

void ts4_push_pair_886965E0(struct Q5kPairSelf *self, unsigned int a, unsigned int b)
{
    unsigned int *pa = &a;
    unsigned int *pb = &b;
    q5k_push_u32(&self->first, a, pa);
    q5k_push_u32(&self->second, b, pb);
}
