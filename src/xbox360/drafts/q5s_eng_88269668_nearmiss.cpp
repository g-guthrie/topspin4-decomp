/* nearmiss: 37 off; only the load order / register choice of the two flag-byte groups (+0x4E4 x12, +0x530 x16) differs: the target loads every byte of a group before storing; explicit locals reproduce that, but MSVC's scheduler picks a different load order (order of the local initialisers moves it, not to the target's). Implicit operator= with plain u8 members interleaves load/store; a POD byte-struct gives memcpy. Check (LTCG /Oc): python3 tools/fn_check_ltcg.py <this> '??4Q5sEngRec540@@QAAAAU0@ABU0@@Z=0x88269668' --flags /Oc --context src/xbox360/pp1_pool_primer.c */
/* Q5S eng r15: copy assignment of a 0x540-byte engine record (0x88269668): two 0x1A0 records (out-of-line
 * Ts4Rec1A0::operator=), a 0x170 record (ts4_record170_assign_88269A28), a 0x34-byte POD block (memcpy),
 * twelve flag bytes, a 0x40-byte 8-aligned block (ld/std loop) and sixteen flag bytes. LTCG /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
typedef unsigned __int64 q5s_u64;
#else
typedef unsigned long long q5s_u64;
#endif

/* The 0x1A0 record matched in q5s_engb_rec1a0_assign.cpp; only its size and out-of-line operator= are used. */
struct Ts4Rec1A0 {
    u32 w[0x1a0 / 4];
    Ts4Rec1A0 &operator=(const Ts4Rec1A0 &o);
};
struct Q5sEngRec540Cfg;
extern "C" Q5sEngRec540Cfg *ts4_record170_assign_88269A28(Q5sEngRec540Cfg *d, const Q5sEngRec540Cfg *s);
struct Q5sEngRec540Cfg {
    u32 w[0x170 / 4];
    Q5sEngRec540Cfg &operator=(const Q5sEngRec540Cfg &o) { ts4_record170_assign_88269A28(this, &o); return *this; }
};
struct Q5sEngRec540Blk34 { u32 w[0x34 / 4]; };
struct Q5sEngRec540Blk40 { q5s_u64 q[8]; };

struct Q5sEngRec540Flags12 {
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11;
    Q5sEngRec540Flags12 &operator=(const Q5sEngRec540Flags12 &o)
    {
        u8 t11 = o.b11;
        u8 t7 = o.b7;
        u8 t0 = o.b0;
        u8 t1 = o.b1;
        u8 t2 = o.b2;
        u8 t3 = o.b3;
        u8 t4 = o.b4;
        u8 t5 = o.b5;
        u8 t6 = o.b6;
        u8 t8 = o.b8;
        u8 t9 = o.b9;
        u8 t10 = o.b10;
        b0 = t0;
        b1 = t1;
        b2 = t2;
        b3 = t3;
        b4 = t4;
        b5 = t5;
        b6 = t6;
        b7 = t7;
        b8 = t8;
        b9 = t9;
        b10 = t10;
        b11 = t11;
        return *this;
    }
};
struct Q5sEngRec540Flags16 {
    u8 b0, b1, b2, b3, b4, b5, b6, b7, b8, b9, b10, b11, b12, b13, b14, b15;
    Q5sEngRec540Flags16 &operator=(const Q5sEngRec540Flags16 &o)
    {
        u8 t11 = o.b11;
        u8 t7 = o.b7;
        u8 t0 = o.b0;
        u8 t1 = o.b1;
        u8 t2 = o.b2;
        u8 t3 = o.b3;
        u8 t4 = o.b4;
        u8 t5 = o.b5;
        u8 t6 = o.b6;
        u8 t8 = o.b8;
        u8 t9 = o.b9;
        u8 t10 = o.b10;
        u8 t12 = o.b12;
        u8 t13 = o.b13;
        u8 t14 = o.b14;
        u8 t15 = o.b15;
        b0 = t0;
        b1 = t1;
        b2 = t2;
        b3 = t3;
        b4 = t4;
        b5 = t5;
        b6 = t6;
        b7 = t7;
        b8 = t8;
        b9 = t9;
        b10 = t10;
        b11 = t11;
        b12 = t12;
        b13 = t13;
        b14 = t14;
        b15 = t15;
        return *this;
    }
};

struct Q5sEngRec540 {
    Ts4Rec1A0 a;                 /* +0x000 */
    Ts4Rec1A0 b;                 /* +0x1A0 */
    Q5sEngRec540Cfg cfg;         /* +0x340 */
    Q5sEngRec540Blk34 blk34;     /* +0x4B0 */
    Q5sEngRec540Flags12 flags4e4;  /* +0x4E4 */
    Q5sEngRec540Blk40 blk40;     /* +0x4F0 */
    Q5sEngRec540Flags16 flags530;  /* +0x530 */
};

/* 0x88269668 */
extern "C" Q5sEngRec540 *ts4_record540_assign_88269668(Q5sEngRec540 *d, const Q5sEngRec540 *s)
{
    *d = *s;
    return d;
}
