/* Set a text property from a C string through a temporary engine string (q5s_nmo24).
 * Route: LTCG, /Oc. The temporary is declared `char *volatile`: its reload after the assign call then
 * lands in r11, the interlocked decrement runs in r10 and the target's `mr r11,r10` appears. With a
 * plain local (or a {char *} struct) MSVC loads it into r9 and decrements straight into r11. */
typedef unsigned int u32;
extern long _InterlockedDecrement(volatile long *value);
#ifdef _MSC_VER
#pragma intrinsic(_InterlockedDecrement)
#endif

typedef struct Q5sNmo24TsMgr Q5sNmo24TsMgr;
typedef struct Q5sNmo24TsMgrVt { void *m0; void *m4; void (*free)(Q5sNmo24TsMgr *m, void *hdr); } Q5sNmo24TsMgrVt;
struct Q5sNmo24TsMgr { Q5sNmo24TsMgrVt *vt; };
/* CStringData-style header 0x10 bytes before the characters. */
typedef struct Q5sNmo24TsHdr { Q5sNmo24TsMgr *mgr; int len; int alloc; long refs; } Q5sNmo24TsHdr;
typedef struct Q5sNmo24TsObj {
    char pad0[0x58];
    void *slot_key;                                 /* +0x58 */
    char pad5c[0x68 - 0x5C];
    char *name;                                     /* +0x68 */
} Q5sNmo24TsObj;

extern void ts4_assign_text_from_c_string(void *dst, const char *src);
extern void ts4_if_call_seq_u32_off0_8819B0C8(void *dst, const void *src);
extern void *ts4_refslot_get_or_create_881CECD0(void *key);
extern void fn_881C31D0(void *slot, void *text, u32 flags);
extern void ts4_if_get_fn_8819B0C8_8820F068(void *o, void *text);

static __inline void q5s_nmo24_ts_release(Q5sNmo24TsHdr *h)
{
    if (_InterlockedDecrement(&h->refs) == 0)
        h->mgr->vt->free(h->mgr, h);
}

/* 0x881FD378: store the string into the ref slot keyed by obj+0x58. */
void ts4_text_set_slot_881FD378(void *self, Q5sNmo24TsObj *o, const char *const *text)
{
    char *volatile tmp;
    (void)self;
    ts4_assign_text_from_c_string((void *)&tmp, *text);
    fn_881C31D0(ts4_refslot_get_or_create_881CECD0(o->slot_key), (void *)&tmp, 0);
    q5s_nmo24_ts_release((Q5sNmo24TsHdr *)(tmp - 0x10));
}

/* 0x881FD418: assign the string to obj+0x68. */
void ts4_text_set_name_881FD418(void *self, Q5sNmo24TsObj *o, const char *const *text)
{
    char *volatile tmp;
    (void)self;
    ts4_assign_text_from_c_string((void *)&tmp, *text);
    ts4_if_call_seq_u32_off0_8819B0C8(&o->name, (void *)&tmp);
    q5s_nmo24_ts_release((Q5sNmo24TsHdr *)(tmp - 0x10));
}

/* 0x881CE950: store the string into the ref slot keyed by the object itself. */
void ts4_text_set_slot_881CE950(void *self, void *o, const char *const *text)
{
    char *volatile tmp;
    (void)self;
    ts4_assign_text_from_c_string((void *)&tmp, *text);
    fn_881C31D0(ts4_refslot_get_or_create_881CECD0(o), (void *)&tmp, 0);
    q5s_nmo24_ts_release((Q5sNmo24TsHdr *)(tmp - 0x10));
}

/* 0x8820CAE8: assign the string through the object's string setter. */
void ts4_text_set_8820CAE8(void *self, void *o, const char *const *text)
{
    char *volatile tmp;
    (void)self;
    ts4_assign_text_from_c_string((void *)&tmp, *text);
    ts4_if_get_fn_8819B0C8_8820F068(o, (void *)&tmp);
    q5s_nmo24_ts_release((Q5sNmo24TsHdr *)(tmp - 0x10));
}
