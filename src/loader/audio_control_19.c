/* Allocate a type-2 request and release it if posting fails. */
typedef unsigned long ts4_word;
extern char lbl_83531690[];
extern char lbl_830009F8[];
ts4_word fn_8316F128(ts4_word, ts4_word, ts4_word, ts4_word);
ts4_word ts4_get_u32_off0_831A1230(ts4_word, ts4_word);
void ts4l_pool_free_83180808(void *);
void ts4l_pool_free_83183080(void *);
ts4_word ts4l_if_call_seq_u32_offc_831A3308();
#ifdef _MSC_VER
void *fn_833E3A30(void *, int, unsigned int);
#else
#include <stddef.h>
void *fn_833E3A30(void *, int, size_t);
#endif

ts4_word fn_83181B70(ts4_word owner, ts4_word first, ts4_word second, ts4_word value)
{
    int status;
    volatile ts4_word *request = (volatile ts4_word *)fn_8316F128(
        (ts4_word)lbl_83531690, 24, 0x20970006, 0);
    if (!request) {
        status = 0x8007000E;
    } else {
        request[1] = value;
        request[0] = 2;
        request[2] = 0;
        request[3] = owner + 8;
        request[4] = first;
        request[5] = second;
        status = ts4_get_u32_off0_831A1230(*(volatile ts4_word *)(owner + 76), (ts4_word)request);
        if (status < 0)
            ts4l_pool_free_83180808((void *)request);
    }
    return status;
}

/* Clamp the current value before clearing the owned buffer and its state. */
ts4_word fn_83183858(ts4_word owner)
{
    float current, low, high;
    ts4_word buffer;
    ts4l_if_call_seq_u32_offc_831A3308(owner);
    current = *(float *)(owner + 100);
    *(volatile ts4_word *)(owner + 80) = 0;
    *(volatile ts4_word *)(owner + 84) = 0;
    *(volatile float *)(owner + 88) = *(float *)lbl_830009F8;
    low = *(volatile float *)(owner + 92);
    if (current < low)
        *(float *)(owner + 100) = low;
    current = *(float *)(owner + 100);
    high = *(float *)(owner + 96);
    if (current > high)
        *(volatile float *)(owner + 100) = high;
    buffer = *(volatile ts4_word *)(owner + 48);
    if (buffer) {
        ts4l_pool_free_83183080((void *)buffer);
        *(volatile ts4_word *)(owner + 48) = 0;
    }
    return (ts4_word)fn_833E3A30((void *)(owner + 40), 0, 40);
}
