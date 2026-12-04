/* 0x881DA4D8: construct n 0x2C-byte elements in place (array placement-new): each non-null slot gets an
 * empty string at +0 from the shared string service (lbl_88D3E418, created by
 * ts4_if_get_u32_lbl_88D45B38_8819A938 when null; block + 0x10) and zeroed +0x1C..+0x28.
 * cx25_core_c.c calls it as fn_881DA4D8, so the name is kept. Lever N: the +0x1C store through a pointer
 * local keeps the +0 store first. LTCG route, /Oc. */
typedef unsigned int u32;
struct Q5sNmo22AcSvc;
typedef struct Q5sNmo22AcSvcVt { void *s[4]; char *(*get_block)(struct Q5sNmo22AcSvc *); } Q5sNmo22AcSvcVt;
typedef struct Q5sNmo22AcSvc { const Q5sNmo22AcSvcVt *vt; } Q5sNmo22AcSvc;
extern Q5sNmo22AcSvc *lbl_88D3E418;
extern Q5sNmo22AcSvc *ts4_if_get_u32_lbl_88D45B38_8819A938(void);
typedef struct Q5sNmo22AcElem {
    char *name;
    u32 pad[6];
    u32 f1c, f20, f24, f28;
} Q5sNmo22AcElem;
void fn_881DA4D8(Q5sNmo22AcElem *p, u32 n)
{
    while (n) {
        Q5sNmo22AcElem *e = p;
        --n;
        ++p;
        if (e) {
            Q5sNmo22AcSvc *s = lbl_88D3E418;
            if (s == 0) s = ts4_if_get_u32_lbl_88D45B38_8819A938();
            e->name = s->vt->get_block(s) + 0x10;
            { u32 *q = &e->f1c; *q = 0; }
            e->f20 = 0;
            e->f24 = 0;
            e->f28 = 0;
        }
    }
}
