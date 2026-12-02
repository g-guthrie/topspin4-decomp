/* 0x88194160: scalar deleting destructor of a buffered-file helper object (vtable lbl_880DD440, base
 * lbl_880DD088): free the node at +0x24 (ts4_handler_run_node_881992A8), clear +0x1C, release the
 * ref-counted string at +0x14 (string data header 0x10 bytes before the characters: manager, length,
 * capacity, refcount; the manager's slot 2 frees it when the count reaches 0), reset to the base vtable
 * and, with bit 0 of the flags, hand the object back to the runner system's pool at +0x7C (system
 * created first through fn_88195368 when lbl_88D3E3A8 is null).
 * Route: LTCG, /Oc. The node free goes through a pointer helper so its load stays after the vtable store. */
typedef unsigned int u32;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif
extern char lbl_880DD440[], lbl_880DD088[];
extern void *lbl_88D3E3A8;
extern void fn_88195368(void);
extern void ts4_handler_run_node_881992A8(void *a, void *p);
extern void ts4_if_get_RtlEnterCriticalSection_8818A4C8(void *pool, void *p);
typedef struct Q5sNmo18SdMgr Q5sNmo18SdMgr;
typedef struct Q5sNmo18SdMgrVt { void *m0; void *m4; void (*free)(Q5sNmo18SdMgr *, void *); } Q5sNmo18SdMgrVt;
struct Q5sNmo18SdMgr { Q5sNmo18SdMgrVt *vt; };
typedef struct Q5sNmo18SdStrData { Q5sNmo18SdMgr *mgr; int len; int alloc; long refs; } Q5sNmo18SdStrData;
typedef struct Q5sNmo18SdSys { u32 f0; char *pools; } Q5sNmo18SdSys;
typedef struct Q5sNmo18SdObj {
    void *vt;
    u32 f4[4];
    char *str;
    u32 f18;
    u32 f1c;
    u32 f20;
    void *node;
} Q5sNmo18SdObj;
static __inline void q5s_nmo18_sd_node_free(void **p)
{
    if (*p != 0) ts4_handler_run_node_881992A8(0, *p);
    *p = 0;
}
static __inline void q5s_nmo18_sd_str_release(Q5sNmo18SdStrData *d)
{
    if (_InterlockedDecrement(&d->refs) == 0) d->mgr->vt->free(d->mgr, d);
}
Q5sNmo18SdObj *ts4_bfile_helper_sdtor_88194160(Q5sNmo18SdObj *self, u32 flags)
{
    self->vt = lbl_880DD440;
    q5s_nmo18_sd_node_free(&self->node);
    self->f1c = 0;
    q5s_nmo18_sd_str_release((Q5sNmo18SdStrData *)self->str - 1);
    self->vt = lbl_880DD088;
    if (flags & 1) {
        if (lbl_88D3E3A8 == 0) fn_88195368();
        ts4_if_get_RtlEnterCriticalSection_8818A4C8(((Q5sNmo18SdSys *)lbl_88D3E3A8)->pools + 0x7c, self);
    }
    return self;
}
