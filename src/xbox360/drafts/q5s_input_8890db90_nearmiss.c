/* nearmiss: 18 off (plain and LTCG alike); logic and instruction selection are exact, the remaining diff is register
 * numbering only: loop 2 loads 'invert' into r7 (target r6) and loop 3 takes r11 as iterator (target r10).
 * Blocker: allocator rotation (regalloc.md R3, open); tried C++ vector/iterator form, struct-array index, inline bit
 * helpers, mode-first locals, perm_auto --targeted (278 candidates, best 17). 0x8890DB90. */
typedef unsigned char u8;
typedef unsigned short u16;

typedef struct Q5sAnalogBind { float *dst; int pad4; int pad8; } Q5sAnalogBind;
typedef struct Q5sDigitalBind { u8 *dst; u8 invert; } Q5sDigitalBind;
typedef struct Q5sBitBind { u8 *dst; u8 mode; } Q5sBitBind;
typedef struct Q5sInputBinding {
    Q5sAnalogBind *analog_begin, *analog_end;
    int pad8;
    Q5sDigitalBind *digital_begin, *digital_end;
    int pad14;
    Q5sBitBind *bit_begin, *bit_end;
    int pad20;
    int control;
} Q5sInputBinding;
typedef struct Q5sInputPad { char pad[0x18]; u8 *state; } Q5sInputPad;

static u8 q5s_is_trigger(int c)
{
    return c == 6 || c == 7;
}

/* 0x8890DB90 (0x11C): push one raw control byte into every bound output. */
void ts4_input_binding_apply_8890DB90(Q5sInputPad *pad, Q5sInputBinding *b, u8 value)
{
    Q5sAnalogBind *a;
    Q5sDigitalBind *d;
    Q5sBitBind *t;
    for (a = b->analog_begin; a != b->analog_end; a++)
        *a->dst = (float)value;
    for (d = b->digital_begin; d != b->digital_end; d++) {
        u8 on;
        if (q5s_is_trigger(b->control))
            on = value > 0x80;
        else
            on = value != 0;
        *d->dst = on;
        if (d->invert)
            *d->dst = !*d->dst;
    }
    for (t = b->bit_begin; t != b->bit_end; t++) {
        u16 w = *(u16 *)(pad->state + (b->control + 12) * 4);
        u8 bit = (w >> 6) & 1;
        if (t->mode != 1)
            bit = (w >> 7) & 1;
        *t->dst = bit;
    }
}
