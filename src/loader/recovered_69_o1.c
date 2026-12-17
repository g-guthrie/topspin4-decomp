/* Recovered loop and conditional paths. Offsets are in bytes. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

ts4_word fn_83170FF0();
ts4_word fn_831A1238();
ts4_word ts4l_if_tail_fn_83413AE8_8340D830();
ts4_word ts4l_loop_call_seq_u32_off4_831806D8();
void ts4l_pool16_clear_83182098();
ts4_word ts4l_pool1_clear_83171DB0();
void ts4l_pool_free_8316F200();
void ts4l_pool_release_831A1198();

/* Loader_DLL.xex 0x83172938: loop_call_seq fn_83170FF0, ts4l_pool_free_8316F200, fn_83170FF0, u32@0xfc, ts4l_pool_free_8316F200, u32@0xfc */
ts4_word fn_83172938(ts4_word a0)
{
    ts4_word t1;
    ts4_word t4;
    ts4_word t8;
    ts4_word t13;

    while (1) {
        t1 = fn_83170FF0((ts4_word)a0);
        if ((ts4_word)t1 == 0) {
            break;
        }
        if ((ts4_word)t1 != 0) {
            ts4l_pool_free_8316F200((ts4_word)t1);
        }
    }
    while (1) {
        t4 = fn_83170FF0((ts4_word)(a0 + 124));
        if ((ts4_word)t4 == 0) {
            break;
        }
        if ((ts4_word)t4 != 0) {
            ts4l_pool_free_8316F200((ts4_word)t4);
        }
    }
    t8 = *(ts4_word *)((char *)(ts4_word)(a0) + 252);
    if ((ts4_word)t8 != 0) {
        ts4l_if_tail_fn_83413AE8_8340D830((ts4_word)t8, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a0) + 248)));
    }
    ts4l_pool1_clear_83171DB0((ts4_word)(a0 + 124));
    t13 = ts4l_pool1_clear_83171DB0((ts4_word)a0);
    return t13;
}

/* Loader_DLL.xex 0x831A14B0: loop_call_seq fn_831A1238, u32@0x8, u32@0x8, ts4l_pool_release_831A1198, ts4l_pool16_clear_83182098, ts4l_loop_call_seq_u32_off4_831806D8 */
ts4_word fn_831A14B0(ts4_word a0)
{
    ts4_word t1;
    ts4_word t3;
    ts4_word t7;

    while (1) {
        t1 = fn_831A1238((ts4_word)(a0 + 8));
        if ((ts4_word)t1 == 0) {
            break;
        }
        t3 = *(ts4_word *)((char *)(ts4_word)(t1) + 8);
        if ((ts4_word)t3 != 5) {
            ts4l_pool_release_831A1198((ts4_word)t1);
        }
    }
    ts4l_pool16_clear_83182098((ts4_word)(a0 + 8));
    t7 = ts4l_loop_call_seq_u32_off4_831806D8((ts4_word)a0);
    return t7;
}
