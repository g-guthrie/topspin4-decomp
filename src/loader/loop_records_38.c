/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

/* Loader_DLL.xex 0x831CDBD0: if_get u16@0x2, u32@0x4, u16@0xc, u16@0xe */
ts4_word fn_831CDBD0(ts4_word a0, ts4_word a1)
{
    unsigned short t1;
    ts4_word t2;
    unsigned short t3;

    (void)a0;
    t1 = *(unsigned short *)((char *)(ts4_word)(a1) + 2);
    if ((ts4_word)t1 != 0 && (ts4_word)t1 <= 32) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
        if ((ts4_word)t2 != 0 && (ts4_word)t2 <= (ts4_word)((327680) | 56320)) {
            t3 = *(unsigned short *)((char *)(ts4_word)(a1) + 12);
            if ((ts4_word)t3 != 0 && (ts4_word)t3 <= (ts4_word)(1048576)) {
                return ((ts4_word)(*(unsigned short *)((char *)(ts4_word)(a1) + 14)) <= 64);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

/* Loader_DLL.xex 0x83218C70. Take the high half of the wrapped
   multiply-add, then mask it to the bucket range. */
ts4_word fn_83218C70(ts4_word key, ts4_word count)
{
    ts4_u64 mixed = (ts4_u64)key * 0xfaf57cee85433e40ULL + 0xfc2d7230d92f2eacULL;
    return (ts4_word)(mixed >> 32) & (count - 1);
}

/* Loader_DLL.xex 0x83268938: if_get u16@0x2, u32@0x4, u16@0xc, u16@0xe */
ts4_word fn_83268938(ts4_word a0, ts4_word a1)
{
    unsigned short t1;
    ts4_word t2;
    unsigned short t3;

    (void)a0;
    t1 = *(unsigned short *)((char *)(ts4_word)(a1) + 2);
    if ((ts4_word)t1 != 0 && (ts4_word)t1 <= 32) {
        t2 = *(ts4_word *)((char *)(ts4_word)(a1) + 4);
        if ((ts4_word)t2 != 0 && (ts4_word)t2 <= (ts4_word)((327680) | 56320)) {
            t3 = *(unsigned short *)((char *)(ts4_word)(a1) + 12);
            if ((ts4_word)t3 != 0 && (ts4_word)t3 <= (ts4_word)(1048576)) {
                return ((ts4_word)(*(unsigned short *)((char *)(ts4_word)(a1) + 14)) <= 64);
            }
            return 0;
        }
        return 0;
    }
    return 0;
}

/* Loader_DLL.xex 0x832A0A68: if_get u64@0x0, u32@0x2c8 */
ts4_word fn_832A0A68(ts4_word a0)
{
    ts4_u64 t1;

    if ((ts4_word)a0 == 0) {
        return -11;
    }
    t1 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 0);
    if ((ts4_u64)t1 != (ts4_u64)(((ts4_u64)((429457408) | 4643) & 0xffffffff) | (((ts4_u64)((429260800) | 276) << 32) & 0xffffffff00000000))) {
        return -12;
    }
    return (((*(ts4_word *)((char *)(ts4_word)(a0) + 712)) == 0) ? -13 : 0);
}

/* Loader_DLL.xex 0x832A5EC8: if_get u64@0x0, u32@0x2c8, u32@0x2c8, u32@0x49b4, u32@0x0 */
ts4_word fn_832A5EC8(ts4_word a0, ts4_word a1)
{
    ts4_u64 t1;
    int t3;

    if ((ts4_word)a0 == 0) {
        return -11;
    }
    t1 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 0);
    if ((ts4_u64)t1 != (ts4_u64)(((ts4_u64)((429457408) | 4643) & 0xffffffff) | (((ts4_u64)((429260800) | 276) << 32) & 0xffffffff00000000))) {
        return -12;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 712);
    if ((int)t3 == 0) {
        return -13;
    }
    if ((ts4_word)a1 == 0) {
        return -3;
    }
    *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 18868));
    return 0;
}

/* Loader_DLL.xex 0x832A7CB0: if_get u64@0x0, u32@0x2c8, u32@0x2c8, u32@0x314, u32@0x3cb0, u32@0x314 */
ts4_word fn_832A7CB0(ts4_word a0, ts4_word a1, ts4_word a2)
{
    ts4_word p21;
    ts4_word p22;
    ts4_word p23;
    ts4_word p24;
    ts4_word p30;
    ts4_word p31;
    ts4_word p32;
    ts4_word p33;
    ts4_u64 t1;
    int t3;
    ts4_word t8;
    int t9;
    int t25;
    ts4_word t28;
    ts4_word t29;
    ts4_word t26;
    ts4_word t27;
    int t12;
    ts4_u64 t16;
    ts4_word t19;
    ts4_word t20;
    ts4_word t17;
    ts4_word t18;
    ts4_word t14;
    ts4_word t15;

    if ((ts4_word)a0 == 0) {
        return -11;
    }
    t1 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 0);
    if ((ts4_u64)t1 != (ts4_u64)(((ts4_u64)((429457408) | 4643) & 0xffffffff) | (((ts4_u64)((429260800) | 276) << 32) & 0xffffffff00000000))) {
        return -12;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 712);
    if ((int)t3 == 0) {
        return -13;
    }
    t8 = *(ts4_word *)((char *)(ts4_word)((((*(ts4_word *)((char *)(ts4_word)(a0) + 788)) + 4342) << 2)) + a0);
    t9 = *(ts4_word *)((char *)(ts4_word)(t8) + 15536);
    if ((int)t9 < 7) {
        t25 = *(ts4_word *)((char *)(ts4_word)(t8) + 14888);
        if ((int)t25 != 0) {
            t28 = *(ts4_word *)((char *)(ts4_word)(t8) + 14912);
            t29 = *(ts4_word *)((char *)(ts4_word)(t8) + 14916);
            p30 = (ts4_word)t28;
            p31 = (ts4_word)t29;
        } else {
            t26 = *(ts4_word *)((char *)(ts4_word)(t8) + 156);
            t27 = *(ts4_word *)((char *)(ts4_word)(t8) + 160);
            p30 = (ts4_word)t26;
            p31 = (ts4_word)t27;
        }
        p32 = (ts4_word)p30;
        p33 = (ts4_word)p31;
    } else {
        t12 = *(ts4_word *)((char *)(ts4_word)(t8) + 21888);
        if ((int)t12 == 1 && (int)(*(ts4_word *)((char *)(ts4_word)(t8) + 14836)) > 0) {
            t16 = *(ts4_u64 *)((char *)(ts4_word)(t8) + 3632);
            if ((ts4_s64)t16 > (ts4_s64)1) {
                t19 = *(ts4_word *)((char *)(ts4_word)(t8) + 22084);
                t20 = *(ts4_word *)((char *)(ts4_word)(t8) + 22088);
                p21 = (ts4_word)t19;
                p22 = (ts4_word)t20;
            } else {
                t17 = *(ts4_word *)((char *)(ts4_word)(t8) + 156);
                t18 = *(ts4_word *)((char *)(ts4_word)(t8) + 160);
                p21 = (ts4_word)t17;
                p22 = (ts4_word)t18;
            }
            p23 = (ts4_word)p21;
            p24 = (ts4_word)p22;
        } else {
            t14 = *(ts4_word *)((char *)(ts4_word)(t8) + 156);
            t15 = *(ts4_word *)((char *)(ts4_word)(t8) + 160);
            p23 = (ts4_word)t14;
            p24 = (ts4_word)t15;
        }
        p32 = (ts4_word)p23;
        p33 = (ts4_word)p24;
    }
    if ((ts4_word)a1 != 0) {
        *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)p32;
    }
    if ((ts4_word)a2 != 0) {
        *(ts4_word *)((char *)(ts4_word)(a2) + 0) = (ts4_word)p33;
    }
    return 0;
}

/* Loader_DLL.xex 0x832A8120: if_get u64@0x0, u32@0x2c8, u32@0x2c8, u32@0x314, u32@0xe80 */
ts4_word fn_832A8120(ts4_word a0)
{
    ts4_u64 t1;
    int t3;

    if ((ts4_word)a0 == 0) {
        return -11;
    }
    t1 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 0);
    if ((ts4_u64)t1 != (ts4_u64)(((ts4_u64)((429457408) | 4643) & 0xffffffff) | (((ts4_u64)((429260800) | 276) << 32) & 0xffffffff00000000))) {
        return -12;
    }
    t3 = *(ts4_word *)((char *)(ts4_word)(a0) + 712);
    if ((int)t3 == 0) {
        return -13;
    }
    return (*(ts4_word *)((char *)(ts4_word)((*(ts4_word *)((char *)(ts4_word)((((*(ts4_word *)((char *)(ts4_word)(a0) + 788)) + 4342) << 2)) + a0))) + 3712));
}

/* Loader_DLL.xex 0x832A8648: if_get u64@0x0, u32@0x2c8, u32@0x5764 */
ts4_word fn_832A8648(ts4_word a0)
{
    ts4_u64 t1;

    if ((ts4_word)a0 != 0) {
        t1 = *(ts4_u64 *)((char *)(ts4_word)(a0) + 0);
        if ((ts4_u64)t1 == (ts4_u64)(((ts4_u64)((429457408) | 4643) & 0xffffffff) | (((ts4_u64)((429260800) | 276) << 32) & 0xffffffff00000000)) && (int)(*(ts4_word *)((char *)(ts4_word)(a0) + 712)) != 0) {
            return (*(ts4_word *)((char *)(ts4_word)(a0) + 22372));
        }
        return 0;
    }
    return 0;
}
