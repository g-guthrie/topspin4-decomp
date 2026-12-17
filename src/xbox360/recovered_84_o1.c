/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;


/* Swing_DLL.xex 0x8828C930: set u16@0x2966, u16@0x2964, u64@0x18, u64@0x18 */
void fn_8828C930(ts4_word a0, ts4_word a1)
{
    float t1;
    float t2;

    t1 = *(float *)((char *)&a1 + 0);
    *(volatile float *)((char *)(ts4_word)(a0) + 12068) = t1;
    t2 = (8.0f);
    *(volatile unsigned short *)((char *)(ts4_word)(a0) + 10598) = (unsigned short)((int)((t1 * t2)) & 0xffff);
    *(volatile unsigned short *)((char *)(ts4_word)(a0) + 10596) = (unsigned short)((int)((t1 * t2)) & 0xffff);
    *(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 24) = (ts4_u64)((*(volatile ts4_u64 *)((char *)(ts4_word)(a0) + 24)) | ((ts4_u64)1 << 54));
    return;
}
