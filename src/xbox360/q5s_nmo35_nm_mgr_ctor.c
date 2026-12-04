/* Swing_DLL.xex 0x888041C0 (0x80, LTCG /Oc): constructor of a manager singleton. Runs the base constructor
 * fn_88617D88, sets vtable lbl_880E3710, constructs the member at +0x1c (fn_8862C390), zeroes +0x90/+0x94/+0x98,
 * initialises two {a, b, c} keys at +0xa0/+0xac to {0, 0xFFFFF, 0} (stored a, c, b), zeroes +0x9c and publishes
 * itself in lbl_88D459F4. Returns this. */
typedef unsigned int u32;
extern const void *lbl_880E3710;
extern void *lbl_88D459F4;
extern void *fn_88617D88(void *self);
extern void *fn_8862C390(void *self);
typedef struct Q5sNmo35K3 { u32 a, b, c; } Q5sNmo35K3;
typedef struct Q5sNmo35Mgr {
    const void *vt;
    char pad4[0x18];
    char m1c[0x74];
    u32 f90, f94, f98, f9c;
    Q5sNmo35K3 ka0, kac;
} Q5sNmo35Mgr;
static __inline void q5s_nmo35_k3_init(Q5sNmo35K3 *k)
{
    k->a = 0;
    k->c = 0;
    k->b = 0xFFFFF;
}
Q5sNmo35Mgr *ts4_mgr_ctor_888041C0(Q5sNmo35Mgr *m)
{
    fn_88617D88(m);
    m->vt = &lbl_880E3710;
    fn_8862C390(m->m1c);
    m->f90 = 0;
    m->f94 = 0;
    m->f98 = 0;
    q5s_nmo35_k3_init(&m->ka0);
    q5s_nmo35_k3_init(&m->kac);
    m->f9c = 0;
    lbl_88D459F4 = m;
    return m;
}
