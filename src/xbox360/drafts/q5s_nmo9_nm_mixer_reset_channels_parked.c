/* PARKED: verified MATCH in fn_check_ltcg but integration fails (icf rename / tooling); spec in work/specs/parked/. Not built. */
/* Swing_DLL.xex 0x88345478 (0x48): reset the mixer's 16 channels. The argument is the mixer's interface at +0x1C
 * (null-checked downcast). Per channel: int array +0x1D0 and +0x290 to 0, float array +0x210 and +0x250 to 0.0f.
 * Then clear the byte at +0x170 and return 0.
 * Match (nmo9 2026-12-02, plain /Oc): lbl_88001A20 is the 0.0f literal (4 zero bytes in .rdata). Writing 0.0f
 * lets MSVC hoist the lfs out of the loop. A load of an extern float stays in the loop.
 * Former draft: src/xbox360/drafts/me_88345478_nearmiss.c (3 off). */
typedef struct Q5sNmo9MxMixer {
    char pad0[0x1c];
    void *iface;
    char pad20[0x170 - 0x20];
    unsigned char dirty;
    char pad171[0x1d0 - 0x171];
    int b[16];
    float a[16];
    float c[16];
    int d[16];
} Q5sNmo9MxMixer;

int ts4_mixer_reset_channels_88345478(void *iface)
{
    Q5sNmo9MxMixer *m = iface ? (Q5sNmo9MxMixer *)((char *)iface - 0x1c) : 0;
    int i;
    for (i = 0; i < 16; i++) {
        m->a[i] = 0.0f;
        m->b[i] = 0;
        m->c[i] = 0.0f;
        m->d[i] = 0;
    }
    m->dirty = 0;
    return 0;
}
