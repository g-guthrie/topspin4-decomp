/* nmo2 2026-12-02: /O1 fixes the f0 reuse: 1 off left, only the fmadds multiply order (target fmadds f0,f1,f0,f13 = x first; ours f0,f1). Not moved under /O1, /Os or /Oc by: k*x, select added first, select or product in locals, address-taken copies of x or of the constant, constant read early into a local, constant through a by-value struct helper, const pointer to the constant. */
/* 0x883CB860: when x > lbl_88029648 returns (int)(x * lbl_88028DFC + (x >= 0 ? lbl_88001978 : lbl_88004444)), else -10000. */
/* Near miss (agAH): /Oc, 3 instructions off: fmadds/fctiwz register allocation (f12/f11 where the target reuses f0). */
extern const float lbl_88029648;
extern const float lbl_88001978;
extern const float lbl_88004444;
extern const float lbl_88028DFC;

int fn_883CB860(float x)
{
    if (x > lbl_88029648)
        return (int)(x * lbl_88028DFC + (x >= 0.0f ? lbl_88001978 : lbl_88004444));
    return -10000;
}
