/* 0x881801B8: pack an array of n quaternions (16-byte float4 records) into 6-byte records, one call to
 * fn_88181FE8 (normalise + quantise, result through an out pointer) per element.
 * Levers: the by-value copy of each source record is an explicit memcpy call (#pragma function(memcpy));
 * an indexed for loop (not pointer bumping) keeps the compare ahead of the register moves; the result goes
 * through an out-param local so the 6-byte copy reads the stack slot, not r3. */
#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned);
#pragma function(memcpy)
#else
#include <string.h>
#endif

typedef struct { float v[4]; } Q5sNmo22QpQuat;
typedef struct { unsigned char b[6]; } Q5sNmo22QpPacked;

void fn_88181FE8(Q5sNmo22QpPacked *ret, const Q5sNmo22QpQuat *q);

void ts4_quat6_pack_array_881801B8(Q5sNmo22QpPacked *dst, const Q5sNmo22QpQuat *src, unsigned int n)
{
    unsigned int i;
    for (i = 0; i < n; i++) {
        Q5sNmo22QpQuat t;
        Q5sNmo22QpPacked o;
        memcpy(&t, &src[i], sizeof t);
        fn_88181FE8(&o, &t);
        dst[i] = o;
    }
}
