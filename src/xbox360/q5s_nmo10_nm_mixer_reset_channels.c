/* Swing_DLL.xex 0x88345478 (0x48): reset the mixer's 16 channels. The argument is the mixer's interface at +0x1C
 * (null-checked downcast). Per channel: int array +0x1D0 and +0x290 to 0, float array +0x210 and +0x250 to 0.0f.
 * Then clear the byte at +0x170 and return 0.
 * Match (nmo10 2026-12-02, plain /Oc): the 0.0f is the .rdata label lbl_88001A20. With a __restrict mixer pointer
 * MSVC knows the stores cannot alias the label, so the in-loop loads are hoisted after mtctr (the literal 0.0f
 * placement). Without __restrict the load stays in the loop; a pre-loop local schedules it before li/addi/mtctr.
 * Former: src/xbox360/q5s_nmo9_nm_mixer_reset_channels.c (literal 0.0f, parked: __real@ symbol). */
typedef struct Q5sNmo10MxMixer {
    char pad0[0x1c];
    void *iface;
    char pad20[0x170 - 0x20];
    unsigned char dirty;
    char pad171[0x1d0 - 0x171];
    int b[16];
    float a[16];
    float c[16];
    int d[16];
} Q5sNmo10MxMixer;

extern const float lbl_88001A20;

int ts4_mixer_reset_channels_88345478(void *iface)
{
    Q5sNmo10MxMixer *__restrict m = iface ? (Q5sNmo10MxMixer *)((char *)iface - 0x1c) : 0;
    int i;

    for (i = 0; i < 16; i++) {
        m->a[i] = lbl_88001A20;
        m->b[i] = 0;
        m->c[i] = lbl_88001A20;
        m->d[i] = 0;
    }
    m->dirty = 0;
    return 0;
}
