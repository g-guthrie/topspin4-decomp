/* Scalar-deleting destructors of engine objects (eng subsystem, Q5S round 3). */
extern void ts4_if_call_seq_lbl_880F7EE4_88617D28(void *self);
extern void ts4_tsu_cleanup_end(void *p);
extern char lbl_880F7940[];
typedef struct Ts4Current { void *vt; char p[0x220]; struct Ts4Current *cur; } Ts4Current;
typedef struct Ts4CurrentMgr { char p[0x220]; Ts4Current *prev; Ts4Current *cur; } Ts4CurrentMgr;
extern Ts4CurrentMgr *lbl_88D45B1C;

/* 0x881A5480: scalar-deleting destructor of the lbl_880F7940 object: inline teardown (clear +0x224, restore the
 * manager's current entry if it is this object, base teardown), then free when bit 0 of flags is set. */
Ts4Current *ts4_current_scalar_dtor_881A5480(Ts4Current *o, unsigned int flags)
{
    Ts4CurrentMgr *m;
    o->vt = lbl_880F7940;
    o->cur = 0;
    m = lbl_88D45B1C;
    if (o == m->cur)
        m->cur = m->prev;
    ts4_if_call_seq_lbl_880F7EE4_88617D28(o);
    if (flags & 1)
        ts4_tsu_cleanup_end(o);
    return o;
}
