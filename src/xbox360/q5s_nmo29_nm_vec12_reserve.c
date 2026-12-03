/*
 * 0x881DA1D8: reserve for a vector of 12-byte elements {p0, data +4, count +8, cap +0xc}; same growth rule
 * as ts4_pv_reserve_881F25F0 (cx25_core_b.c): first allocation exact, later ones cap + clamp(count/8, 4, 0x400)
 * or n if larger, copy with fn_88562DC0 and free the old buffer.
 * Checked: python3 tools/fn_check_ltcg.py src/xbox360/q5s_nmo29_nm_vec12_reserve.c
 *          ts4_vec12_reserve_881DA1D8=0x881DA1D8 --flags /Oc   -> MATCH (ltcg)
 */
typedef unsigned int u32;
typedef struct Q5sNmo29V12El { u32 a, b, c; } Q5sNmo29V12El;
typedef struct Q5sNmo29V12 { u32 p0; Q5sNmo29V12El *data; u32 count; u32 cap; } Q5sNmo29V12;
extern void *ts4_if_call_seq_u32_off0_8818C588(void *self, u32 bytes);
extern void fn_88562DC0(void *d, const void *s, u32 n);
extern void ts4_handler_run_node_881992A8(void *h, void *p);
void ts4_vec12_reserve_881DA1D8(Q5sNmo29V12 *v, u32 n)
{
    if (n > v->cap) {
        if (v->data == 0) {
            v->data = (Q5sNmo29V12El *)ts4_if_call_seq_u32_off0_8818C588(v, n * sizeof(Q5sNmo29V12El));
            if (v->data != 0) v->cap = n;
        } else {
            u32 step = v->count >> 3;
            u32 sum;
            u32 nc;
            Q5sNmo29V12El *nb;
            if (step < 4) step = 4;
            else if (step > 0x400) step = 0x400;
            sum = v->cap + step;
            nc = (n < sum) ? sum : n;
            nb = (Q5sNmo29V12El *)ts4_if_call_seq_u32_off0_8818C588(v, nc * sizeof(Q5sNmo29V12El));
            if (nb != 0) {
                fn_88562DC0(nb, v->data, v->count * sizeof(Q5sNmo29V12El));
                if (v->data != 0) ts4_handler_run_node_881992A8(0, v->data);
                v->data = nb;
                v->cap = nc;
            }
        }
    }
}
