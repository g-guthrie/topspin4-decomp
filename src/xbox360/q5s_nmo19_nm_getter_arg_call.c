/* q5s_nmo19: forwards (a, b) plus a 24-byte by-value argument block {id, 3 unset words, 0, getter}
 * to fn_881E9B28. The block is passed in r5/r6/r7 (ld from the stack), which is why the words
 * between id and the callback are never written. */
typedef unsigned int u32;
typedef struct Q5sNmo19GaArg {
    u32 id;
    u32 pad[3];
    u32 ctx;
    u32 (*fn)(void *);
} Q5sNmo19GaArg;
extern u32 ts4_get_u32_off0_881D3FD0(void *p);
extern void fn_881E9B28(void *a, void *b, Q5sNmo19GaArg arg);

void ts4_call_with_u32_getter_882198D0(void *a, void *b, u32 id)
{
    Q5sNmo19GaArg arg;
    arg.id = id;
    arg.ctx = 0;
    arg.fn = ts4_get_u32_off0_881D3FD0;
    fn_881E9B28(a, b, arg);
}
