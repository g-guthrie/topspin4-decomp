/* Renderer: table of 0x134-byte named load entries (singleton lbl_88D45A74), looked up by the CRC-32 of a
 * name. LTCG route, /Oc. */
typedef unsigned int u32;

#ifdef _MSC_VER
typedef unsigned int ts4_uptr;
#else
typedef unsigned long ts4_uptr;
#endif

/* object with a deleting destructor in virtual slot 0 and a stop/cancel call in slot +0x14 */
typedef struct Ts4RendLoadObj Ts4RendLoadObj;
typedef struct Ts4RendLoadObjVt {
    void (*destroy)(Ts4RendLoadObj *obj, int free_it);  /* +0x00 V 887193A8 */
    void *slot_04[4];
    void (*stop)(Ts4RendLoadObj *obj);                  /* +0x14 V 887193A8 */
} Ts4RendLoadObjVt;
struct Ts4RendLoadObj { Ts4RendLoadObjVt *vt; };

typedef struct Ts4RendLoadEntry {
    char pad_0000[0x10C];
    u32 name_crc;           /* +0x10C V 886F5BD0 */
    int owner;              /* +0x110 V 887193A8 (88719330): object destroyed on cancel; tested signed */
    int buffer;             /* +0x114 V 887193A8: freed with ts4_registry_dispatch_888860A0; tested signed */
    unsigned char cancel_keep;  /* +0x118 V 887193A8: cancel flag; when 0 the result object is stopped and destroyed */
    int state;              /* +0x11C V 886F5BD0 88745678 887193A8: 0/1 = done (1 has a result), 2 = in progress, 3 = waiting / cancelled */
    char pad_0120[4];
    int stream;             /* +0x124 V 887193A8: closed (886F9C80) and freed on cancel; tested signed */
    u32 f_128;              /* +0x128 V 887193A8: cleared */
    u32 f_12C;              /* +0x12C V 887193A8: cleared */
    Ts4RendLoadObj *result; /* +0x130 V 886F5BD0 887193A8 */
} Ts4RendLoadEntry;         /* size 0x134 V 886F5BD0 (stride) */

typedef struct Ts4RendLoadTable {
    Ts4RendLoadEntry *begin;    /* +0x00 V 886F5BD0 */
    Ts4RendLoadEntry *end;      /* +0x04 V 886F5BD0 */
} Ts4RendLoadTable;

typedef struct Ts4RendNamed { const char *name; /* +0x00 V 886F5BD0 */ } Ts4RendNamed;

extern Ts4RendLoadTable *lbl_88D45A74;
extern void *lbl_88D42940;      /* event handle */
extern void *lbl_88D41FDC;      /* waitable handle */
extern void ts4_registry_dispatch_888860A0(void *p);
extern void ts4_if_call_seq_u32_off0_886F9C80(void *p);
extern void ts4_tsu_cleanup_end(void *p);
extern u32 ts4_crc32_cstr_seed_88608590(u32 seed, const char *s);
extern void ts4_if_call_seq_u32_off0_886ED438(Ts4RendLoadTable *table);
extern void ts4_if_call_seq_NtSetEvent_8857C1F8(void *event);
extern void ts4_tailcall_fn_88582F30_8857A128(void *handle, int timeout);

/* 0x886F5BD0: find the entry named like `self`; take its result when its state is 1, or after running
 * ts4_if_call_seq_u32_off0_886ED438 on the table when its state is 2. With a non-empty table, set the event
 * lbl_88D42940 and wait on lbl_88D41FDC without timeout. Returns the result, 0 when none. */
Ts4RendLoadObj *ts4_rend_load_table_take_result_886F5BD0(Ts4RendNamed *self)
{
    Ts4RendLoadTable *table = lbl_88D45A74;
    Ts4RendLoadObj *result = 0;
    u32 crc = ts4_crc32_cstr_seed_88608590(0, self->name);
    Ts4RendLoadEntry *e;
    for (e = table->begin; e < table->end; e++) {
        if (e->name_crc == crc) {
            if (e->state == 1) result = e->result;
            if (e->state == 2) {
                ts4_if_call_seq_u32_off0_886ED438(table);
                result = e->result;
            }
            break;
        }
    }
    if (table->begin != table->end) {
        ts4_if_call_seq_NtSetEvent_8857C1F8(lbl_88D42940);
        ts4_tailcall_fn_88582F30_8857A128(lbl_88D41FDC, -1);
    }
    return result;
}

typedef unsigned char u8;
extern Ts4RendLoadEntry *ts4_call_seq_fn_88163B90_88736BB8(Ts4RendLoadEntry *out, Ts4RendNamed *src);   /* build an entry */
extern void ts4_loop_call_seq_u32_off0_88721D98(Ts4RendLoadTable *table, Ts4RendLoadEntry *entry);      /* append */

/* 0x88745678: poll the entry named like `self`. A state-3 entry is moved to state 2 and the event
 * lbl_88D42940 is set; returns 1 when the entry's state is 1 or 0. When there is no entry yet, build one
 * from `self`, append it to the table and return 0. */
u8 ts4_rend_load_table_poll_88745678(Ts4RendNamed *self)
{
    Ts4RendLoadTable *table = lbl_88D45A74;
    u32 crc = ts4_crc32_cstr_seed_88608590(0, self->name);
    Ts4RendLoadEntry *e;
    for (e = table->begin; e < table->end; e++) {
        if (e->name_crc == crc) {
            if (e->state == 3) {
                e->state = 2;
                ts4_if_call_seq_NtSetEvent_8857C1F8(lbl_88D42940);
            }
            return e->state == 1 || e->state == 0;
        }
    }
    {
        Ts4RendLoadEntry fresh;
        ts4_call_seq_fn_88163B90_88736BB8(&fresh, self);
        ts4_loop_call_seq_u32_off0_88721D98(lbl_88D45A74, &fresh);
    }
    return 0;
}

/* object at engine singleton lbl_88D45B1C +0x224, asked by name through virtual slot +0x44 */
typedef struct Ts4RendNameSource Ts4RendNameSource;
typedef struct Ts4RendNameSourceVt {
    void *slot_00[17];
    int (*query)(Ts4RendNameSource *src, const char *name);     /* +0x44 V 886F5A00 */
} Ts4RendNameSourceVt;
struct Ts4RendNameSource { Ts4RendNameSourceVt *vt; };
typedef struct Ts4RendEngine224 { char pad_0000[0x224]; Ts4RendNameSource *names; /* +0x224 V 886F5A00 */ } Ts4RendEngine224;
extern Ts4RendEngine224 *lbl_88D45B1C;

/* 0x886F5A00: state query by name. With an entry: finish a state-2 entry through
 * ts4_if_call_seq_u32_off0_886ED438, then return 1 for state 1, else state != 0. Without one: with a
 * non-empty table set the event and wait (as 0x886F5BD0), then ask the engine's name source. */
int ts4_rend_load_table_query_886F5A00(const char *name)
{
    Ts4RendLoadTable *table = lbl_88D45A74;
    u32 crc = ts4_crc32_cstr_seed_88608590(0, name);
    Ts4RendLoadEntry *begin = table->begin, *end = table->end;
    Ts4RendLoadEntry *e;
    for (e = begin; e < end; e++) {
        if (e->name_crc == crc) {
            if (e->state == 2) ts4_if_call_seq_u32_off0_886ED438(table);
            if (e->state == 1) return 1;
            return e->state != 0;
        }
    }
    if (begin != end) {
        ts4_if_call_seq_NtSetEvent_8857C1F8(lbl_88D42940);
        ts4_tailcall_fn_88582F30_8857A128(lbl_88D41FDC, -1);
    }
    return lbl_88D45B1C->names->vt->query(lbl_88D45B1C->names, name);
}

/* 0x887193A8: cancel the entry whose result object is `result`: record the flag, set state 3, destroy the
 * owner, free the buffer, stop and destroy the result object unless `keep`, close and free the stream, and
 * clear the entry's pointers. */
void ts4_rend_load_table_cancel_887193A8(Ts4RendLoadObj *result, unsigned char keep)
{
    Ts4RendLoadTable *table = lbl_88D45A74;
    u32 n = (u32)(table->end - table->begin);
    u32 i;
    for (i = 0; i < n; i++) {
        Ts4RendLoadEntry *e = &table->begin[i];
        if (e->result == result) {
            void *stream;
            e->cancel_keep = keep;
            e->state = 3;
            if (e->owner) ((Ts4RendLoadObj *)(ts4_uptr)e->owner)->vt->destroy((Ts4RendLoadObj *)(ts4_uptr)e->owner, 1);
            if (e->buffer) ts4_registry_dispatch_888860A0((void *)(ts4_uptr)e->buffer);
            if (!e->cancel_keep) {
                if (e->result) {
                    e->result->vt->stop(e->result);
                    if (e->result) e->result->vt->destroy(e->result, 1);
                }
            }
            stream = (void *)(ts4_uptr)e->stream;
            if ((int)(ts4_uptr)stream) {
                ts4_if_call_seq_u32_off0_886F9C80(stream);
                ts4_tsu_cleanup_end(stream);
            }
            e->stream = 0;
            e->buffer = 0;
            e->owner = 0;
            e->f_128 = 0;
            e->f_12C = 0;
            e->result = 0;
            e->cancel_keep = 0;
            return;
        }
    }
}

/* 0x10C-byte named request record; the name pointer comes first */
typedef struct Ts4RendLoadRequest { Ts4RendNamed named; char pad_0004[0x108]; } Ts4RendLoadRequest;
typedef struct Ts4RendLoadRequestVec { Ts4RendLoadRequest *begin; Ts4RendLoadRequest *end; } Ts4RendLoadRequestVec;
typedef struct Ts4RendLoadBatch {
    char pad_0000[0x13C];
    Ts4RendLoadRequestVec requests;     /* +0x13C V 88745E38 */
} Ts4RendLoadBatch;

#ifdef _MSC_VER
#define TS4_REND_INLINE static __forceinline
#else
#define TS4_REND_INLINE static inline
#endif
TS4_REND_INLINE u32 ts4_rend_load_requests_size(Ts4RendLoadRequestVec *v) { return (u32)(v->end - v->begin); }
TS4_REND_INLINE Ts4RendLoadRequest *ts4_rend_load_requests_at(Ts4RendLoadRequestVec *v, u32 i) { return &v->begin[i]; }

/* 0x88745E38: poll every request of the batch (0x88745678 inlined); 1 when all are done, 0 at the first
 * one that is not. */
int ts4_rend_load_batch_poll_all_88745E38(Ts4RendLoadBatch *self)
{
    u32 i;
    for (i = 0; i < ts4_rend_load_requests_size(&self->requests); i++) {
        if (!ts4_rend_load_table_poll_88745678(&ts4_rend_load_requests_at(&self->requests, i)->named)) return 0;
    }
    return 1;
}
