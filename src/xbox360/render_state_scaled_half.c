/* The incoming word holds an IEEE single. Scale it by the shared 8.0f
 * constant, store the low halfword, then mark group 52 pending. */
typedef unsigned int u32;
typedef unsigned long long u64;
typedef union { u32 bits; float value; } FloatWord;
extern const float lbl_880C8FA0;

#ifdef _MSC_VER
void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)
#else
#define _ReadWriteBarrier() ((void)0)
#endif

void ts4_cfg_scaled_half_8828C1C8(char *state, FloatWord input)
{
    float scale = lbl_880C8FA0;
    *(unsigned short *)(state + 0x296e) = (unsigned short)(u32)(input.value * scale);
    _ReadWriteBarrier();
    *(u64 *)(state + 0x18) |= 1ULL << 52;
}
