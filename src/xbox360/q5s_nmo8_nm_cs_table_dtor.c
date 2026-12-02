/* 0x8819A1D8 / 0x8819A630: destructors of two tables that hold 32 (16) 0x38-byte entries at +0x20,
 * each released through ts4_if_get_RtlEnterCriticalSection_8818A360, followed by a vtable-only
 * member shell (lbl_880D19F0) at the end. The derived vtable is stored first, the shell vtable next,
 * the entries are released back to front, and the base vtable lbl_880DD750 is stored last.
 * Lever N: writing the shell vtable through a pointer to the field puts the derived vtable store
 * ahead of the `mr r29,r3` copy of self (a direct store leaves them swapped, 2 off). */
typedef struct Q5sNmo8CsElem { char b[0x38]; } Q5sNmo8CsElem;
typedef struct Q5sNmo8CsTab32 {
    const void *vt;
    char pad04[0x1c];
    Q5sNmo8CsElem e[32];    /* +0x020 */
    const void *m_vt;       /* +0x720 */
} Q5sNmo8CsTab32;
typedef struct Q5sNmo8CsTab16 {
    const void *vt;
    char pad04[0x1c];
    Q5sNmo8CsElem e[16];    /* +0x020 */
    const void *m_vt;       /* +0x3A0 */
} Q5sNmo8CsTab16;
extern char lbl_880DD780[];
extern char lbl_880DD798[];
extern char lbl_880DD750[];
extern char lbl_880D19F0[];
extern void ts4_if_get_RtlEnterCriticalSection_8818A360(void *p);

void ts4_cs_table32_dtor_8819A1D8(Q5sNmo8CsTab32 *self)
{
    Q5sNmo8CsElem *p;
    int n;
    self->vt = lbl_880DD780;
    {
        const void **mp = &self->m_vt;
        *mp = lbl_880D19F0;
    }
    p = &self->e[32];
    for (n = 31; n >= 0; n--) {
        --p;
        ts4_if_get_RtlEnterCriticalSection_8818A360(p);
    }
    self->vt = lbl_880DD750;
}

void ts4_cs_table16_dtor_8819A630(Q5sNmo8CsTab16 *self)
{
    Q5sNmo8CsElem *p;
    int n;
    self->vt = lbl_880DD798;
    {
        const void **mp = &self->m_vt;
        *mp = lbl_880D19F0;
    }
    p = &self->e[16];
    for (n = 15; n >= 0; n--) {
        --p;
        ts4_if_get_RtlEnterCriticalSection_8818A360(p);
    }
    self->vt = lbl_880DD750;
}
