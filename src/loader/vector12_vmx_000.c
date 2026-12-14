/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (Loader_DLL.xex, Xbox 360,
   MSVC 16.00.10224.00). The original address is in the comment above each
   definition. Parameters are untyped words (a0 = this/first argument); field
   accesses are by byte offset. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
#include "../xbox360/ts4_vector.h"

ts4_word fn_834D4310();
ts4_word fn_834D54E0(ts4_word, ts4_word, ts4_word, __vector4, __vector4);
ts4_word fn_834D5698(ts4_word, ts4_word, ts4_word, __vector4, __vector4);
ts4_word fn_834D57D0(ts4_word, ts4_word, ts4_word, __vector4, __vector4);

/* Loader_DLL.xex 0x834D5BE0: call_seq fn_834D4310, fn_834D54E0 */
ts4_word ts4l_call_seq_fn_834D4310_834D5BE0(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv7;
    __vector4 vv8;
    ts4_word loc50[8];
    ts4_word t9;

    vv1 = __vspltish(2);
    vv2 = __vspltish(8);
    vv3 = __vslh(vv2, vv1);
    vv4 = *(__vector4 *)((ts4_word)(a3 + 1120));
    vv5 = __vsubshs(vv3, vv4);
    *(__vector4 *)((ts4_word)((ts4_word)&loc50[0])) = vv5;
    fn_834D4310((ts4_word)(a0 + -1), (ts4_word)a1, (ts4_word)a2, (ts4_word)a4, (ts4_word)0);
    vv7 = *(__vector4 *)((ts4_word)((ts4_word)&loc50[0]));
    vv8 = __vspltish(6);
    t9 = fn_834D54E0((ts4_word)a2, (ts4_word)a4, (ts4_word)0, vv8, vv7);
    return t9;
}

/* Loader_DLL.xex 0x834D6430: call_seq fn_834D4310, fn_834D5698 */
ts4_word ts4l_call_seq_fn_834D4310_834D6430(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv5;
    __vector4 vv6;
    ts4_word loc50[8];
    ts4_word t7;

    vv1 = __vspltish(8);
    vv2 = *(__vector4 *)((ts4_word)(a3 + 1120));
    vv3 = __vsubshs(vv1, vv2);
    *(__vector4 *)((ts4_word)((ts4_word)&loc50[0])) = vv3;
    fn_834D4310((ts4_word)(a0 + -1), (ts4_word)a1, (ts4_word)a2, (ts4_word)a4, (ts4_word)0);
    vv5 = *(__vector4 *)((ts4_word)((ts4_word)&loc50[0]));
    vv6 = __vspltish(4);
    t7 = fn_834D5698((ts4_word)a2, (ts4_word)a4, (ts4_word)0, vv6, vv5);
    return t7;
}

/* Loader_DLL.xex 0x834D6C78: call_seq fn_834D4310, fn_834D57D0 */
ts4_word ts4l_call_seq_fn_834D4310_834D6C78(ts4_word a0, ts4_word a1, ts4_word a2, ts4_word a3, ts4_word a4)
{
    __vector4 vv1;
    __vector4 vv2;
    __vector4 vv3;
    __vector4 vv4;
    __vector4 vv5;
    __vector4 vv7;
    __vector4 vv8;
    ts4_word loc50[8];
    ts4_word t9;

    vv1 = __vspltish(2);
    vv2 = __vspltish(8);
    vv3 = __vslh(vv2, vv1);
    vv4 = *(__vector4 *)((ts4_word)(a3 + 1120));
    vv5 = __vsubshs(vv3, vv4);
    *(__vector4 *)((ts4_word)((ts4_word)&loc50[0])) = vv5;
    fn_834D4310((ts4_word)(a0 + -1), (ts4_word)a1, (ts4_word)a2, (ts4_word)a4, (ts4_word)0);
    vv7 = *(__vector4 *)((ts4_word)((ts4_word)&loc50[0]));
    vv8 = __vspltish(6);
    t9 = fn_834D57D0((ts4_word)a2, (ts4_word)a4, (ts4_word)0, vv8, vv7);
    return t9;
}
