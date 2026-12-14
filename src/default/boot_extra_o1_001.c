/* Small accessor / thunk / call-sequence functions produced by tools/asm2c
   and verified byte-for-byte with tools/fn_check.py (default.xex, Xbox 360,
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

extern char lbl_82000F18[];
void ts4d_crt_free_820101A8(void *);

/* default.xex 0x820111B8: if_call_seq u32@0x24, u32@0x24, ts4d_crt_free_820101A8, u32@0x2c, ts4d_crt_free_820101A8, u32@0x34 */
void ts4d_release_owned_buffers_820111B8(ts4_word a0)
{
    ts4_word t2;
    ts4_word t5;
    ts4_word t8;
    ts4_word t11;
    ts4_word t14;
    ts4_word t17;
    ts4_word t20;
    ts4_word t23;

    if ((ts4_word)a0 != 0) {
        t2 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 36);
        if ((ts4_word)t2 != 0) {
            ts4d_crt_free_820101A8((void *)t2);
        }
        t5 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 44);
        if ((ts4_word)t5 != 0) {
            ts4d_crt_free_820101A8((void *)t5);
        }
        t8 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 52);
        if ((ts4_word)t8 != 0) {
            ts4d_crt_free_820101A8((void *)t8);
        }
        t11 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 60);
        if ((ts4_word)t11 != 0) {
            ts4d_crt_free_820101A8((void *)t11);
        }
        t14 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 64);
        if ((ts4_word)t14 != 0) {
            ts4d_crt_free_820101A8((void *)t14);
        }
        t17 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 68);
        if ((ts4_word)t17 != 0) {
            ts4d_crt_free_820101A8((void *)t17);
        }
        t20 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 72);
        if ((ts4_word)t20 != 0) {
            ts4d_crt_free_820101A8((void *)t20);
        }
        t23 = *(volatile ts4_word *)((char *)(ts4_word)(a0) + 92);
        if ((ts4_word)t23 != (ts4_word)(ts4_word)lbl_82000F18) {
            ts4d_crt_free_820101A8((void *)t23);
        }
        ts4d_crt_free_820101A8((void *)a0);
    }
    return;
}
