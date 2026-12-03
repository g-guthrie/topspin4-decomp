/* nmo31: 0x887B60F8 runs only when the owner is enabled (+0xC4). It formats "(idx+1, true/false)" into a temporary engine string, stores the string in the ref slot keyed by +0x58, then releases it. The name stays fn_887B60F8 because q5s_nmo29_nm_record_mark_dirty.c calls it by that name. LTCG route with cw8_ctx_forward_varargs.c as context (the same pattern as q5s_nmo24_nm_fmt_slot.c). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo31BsMgr Q5sNmo31BsMgr;
typedef struct Q5sNmo31BsMgrVt {
    void *m0, *m4, *m8, *mc;
    char *(*nil)(Q5sNmo31BsMgr *m);
} Q5sNmo31BsMgrVt;
struct Q5sNmo31BsMgr { Q5sNmo31BsMgrVt *vt; };
typedef struct Q5sNmo31BsOwner { u8 pad[0x58]; void *key; u8 pad2[0xc4 - 0x5c]; u8 enabled; } Q5sNmo31BsOwner;

extern Q5sNmo31BsMgr *fn_881519D0(void);
extern long ts4_forward_varargs_8819BEF0(long s, long fmt, ...);
extern void *ts4_refslot_get_or_create_881CECD0(void *key);
extern void fn_881C3350(void *slot, void *text);
extern void ts4_call_seq_u32_off0_8819AD80(void *p);
extern const char lbl_880EAD8C[], lbl_880D1B30[];
extern unsigned char g_ts4_true_string[];

void fn_887B60F8(Q5sNmo31BsOwner *self, u8 idx, u8 flag)
{
    char *s;
    if (self->enabled) {
        Q5sNmo31BsMgr *m = fn_881519D0();
        s = m->vt->nil(m) + 0x10;
        ts4_forward_varargs_8819BEF0((long)&s, (long)lbl_880EAD8C, idx + 1,
                                     flag ? (const char *)g_ts4_true_string : lbl_880D1B30);
        fn_881C3350(ts4_refslot_get_or_create_881CECD0(self->key), &s);
        ts4_call_seq_u32_off0_8819AD80(&s);
    }
}
