#include <assert.h>
#include <string.h>
#include "../../src/xbox360/vector_copy_8847E770.c"

unsigned int lbl_88CACF08 = 17;
static unsigned allocations, releases;
static __vector4 old[3], fresh[3];

void *KeTlsGetValue(unsigned int index)
{
    assert(index == 17);
    return &allocations;
}

void *fn_8841A510(void *allocator, unsigned int size, int kind)
{
    assert(allocator == &allocations && size == 48 && kind == 0x17);
    ++allocations;
    return fresh;
}

void fn_8841A590(void *allocator, void *object, unsigned int size, int kind)
{
    assert(allocator == &allocations && object == old && size == 16 && kind == 0x17);
    assert(allocations == 0);
    ++releases;
}

int main(void)
{
    __vector4 input[3] = {{{1, 2, 3, 4}}, {{5, 6, 7, 8}}, {{9, 10, 11, 12}}};
    VecOwner owner = {{0}, {input, 3, 3}};
    for (unsigned flags = 0; flags < 4; ++flags) {
        for (int cap = 1; cap <= 3; cap += 2) {
            unsigned original = (flags << 30) | (unsigned)cap;
            VecBuf out = {old, 1, (int)original};
            memset(old, 0, sizeof old);
            memset(fresh, 0, sizeof fresh);
            allocations = releases = 0;
            ts4_copy_vector_buffer_8847E770(&owner, &out);
            assert(allocations == (cap < 3));
            assert(releases == (cap < 3 && !(flags & 2)));
            assert(out.data == (cap < 3 ? fresh : old));
            assert(out.count == 3 && memcmp(out.data, input, sizeof input) == 0);
            assert((unsigned)out.capFlags == (cap < 3 ? (original & 0x40000000u) | 3u : original));
        }
    }
    VecBuf out = {old, 2, 3};
    owner.vecs.count = 0;
    ts4_copy_vector_buffer_8847E770(&owner, &out);
    assert(out.count == 0 && out.data == old && !allocations && !releases);
    return 0;
}
