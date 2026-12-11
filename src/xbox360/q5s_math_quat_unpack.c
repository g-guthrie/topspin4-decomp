/* q5s math: unpack 16-bit compressed unit quaternions (x, y, z stored, w rebuilt). */
#ifdef _MSC_VER
void *memcpy(void *dst, const void *src, unsigned int n);
#pragma function(memcpy)
double sqrt(double);
#pragma intrinsic(sqrt)
#else
#include <string.h>
#include <math.h>
#endif

/* 6-byte packed quaternion: each component is (c / 65535) * 2 - 1. Packed, so the copy is a byte loop. */
#pragma pack(push, 1)
typedef struct Ts4PackedQuat { unsigned short x, y, z; } Ts4PackedQuat;
#pragma pack(pop)
typedef struct Ts4Quat { float x, y, z, w; } Ts4Quat;

extern const float g_ts4_event_value[8];      /* [0] = 0.0f, [7] = 2.0f */
extern const float g_ts4_script_constants[];  /* [0] = 1.0f, [54] = 1.0f / 65535 */

/* 0x88180228: dst[i] = unpack(src[i]) for count entries; w = sqrt(1 - |xyz|^2), or 0 when |xyz| > 1. */
void ts4_unpack_quats_88180228(Ts4Quat *dst, const Ts4PackedQuat *src, unsigned int count)
{
    if (count != 0) {
        Ts4Quat *d = dst;
        const Ts4PackedQuat *s = src;
        int n = count;
        float zero = g_ts4_event_value[0];
        float one = g_ts4_script_constants[0];
        float two = g_ts4_event_value[7];
        float k = g_ts4_script_constants[54];
        do {
            Ts4PackedQuat p = *s;
            float sum;
            Ts4Quat q;
            {
                float fz = (float)p.z;
                q.z = fz * two;
            }
            q.z = q.z * k - one;
            q.x = (float)p.x * two;
            q.y = (float)p.y * two;
            q.x = q.x * k - one;
            q.y = q.y * k - one;
            sum = q.y * q.y + (q.x * q.x + q.z * q.z);
            if (sum <= one)
                q.w = (float)sqrt(one - sum);
            else
                q.w = zero;
            memcpy(d, &q, sizeof(q));
            s++;
            d++;
        } while (--n);
    }
}
