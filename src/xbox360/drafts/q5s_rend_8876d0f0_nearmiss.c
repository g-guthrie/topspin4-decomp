/* nearmiss: about 29 off (LTCG /Oc, no primer); 0x8876D0F0 resets a 0x70-byte record (eight doubles at +0x28).
 * Blocker: the target loads the 0.0 double (g_ts4_script_constants+0x58) into f0 AFTER the float store at +8
 * reuses f0, and keeps the int stores +0x18..+0x24 ahead of the doubles; a literal or const read is hoisted to the
 * entry (f13/f0 split), a non-const read is not hoisted above the stores. The interleave d/byte stores is the
 * scheduler's. Needs the form that places a constant double load after the first float store. */
typedef unsigned int u32;
typedef unsigned char u8;
extern const float g_ts4_event_value;
extern const float g_ts4_script_constants[];
#define DZ (*(const double *)&g_ts4_script_constants[22])
typedef struct T {
    u32 w0, w4; float f8; u32 wc; int w10, w14; u32 w18, w1c; u32 w20, w24;
    double d[8]; u8 b[4]; u32 w6c;
} T;


void f1(T *t) {
    double z;
    t->f8 = g_ts4_event_value; t->wc = 0; t->w10 = -1; t->w14 = -1;
    z = DZ;
    t->w18 = 0; t->w1c = 0;
    t->w20 = 0x165BBDE9; t->w24 = 0xB6C65665;
    t->d[0] = z; t->d[1] = z; t->b[0] = 0; t->d[2] = z; t->b[1] = 0; t->d[3] = z; t->b[2] = 0; t->d[4] = z; t->b[3] = 0;
    t->d[5] = z; t->w0 = 0; t->d[6] = z; t->w4 = 0; t->d[7] = z; t->w6c = 0;
}
