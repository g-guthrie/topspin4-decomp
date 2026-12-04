/* Static destructor of a global engine string (registered with atexit by 881E7948) (q5s_nmo24).
 * Route: LTCG, /Oc. Name kept as fn_88AFF268: d5g_arg_hoist_881E7948.c takes its address by that name. */
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

typedef struct Q5sNmo24GsMgr Q5sNmo24GsMgr;
typedef struct Q5sNmo24GsMgrVt { void *m0; void *m4; void (*free)(Q5sNmo24GsMgr *m, void *hdr); } Q5sNmo24GsMgrVt;
struct Q5sNmo24GsMgr { Q5sNmo24GsMgrVt *vt; };
typedef struct Q5sNmo24GsHdr { Q5sNmo24GsMgr *mgr; int len; int alloc; long refs; } Q5sNmo24GsHdr;

extern char *lbl_88D4D8E4;

static __inline void q5s_nmo24_gs_release(Q5sNmo24GsHdr *h)
{
    if (_InterlockedDecrement(&h->refs) == 0)
        h->mgr->vt->free(h->mgr, h);
}

/* 0x88AFF268 */
void fn_88AFF268(void)
{
    q5s_nmo24_gs_release((Q5sNmo24GsHdr *)(lbl_88D4D8E4 - 0x10));
}
