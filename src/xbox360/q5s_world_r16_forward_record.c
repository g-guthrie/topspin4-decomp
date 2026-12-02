/* 0x888DD560: forward a world record to the 0x78DA910B service and post the matching event.
 * Looks the record's id (+0x0C) up in the owner's 0x50-byte slot table (+0x20 -> +0x2C/+0x30);
 * when the slot has an object and the service exists, calls the service's slot 10 with the record
 * key (+0x08, by address), the slot object, the two digit flags (+0x25, +0x26, true when the digit is 1) and +0x28. The service
 * may rewrite the key; four key values map to a 0x9C9C0A0B event (id and side) that is posted
 * through 0x888DAEE8. Plain route, /Oc. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldFwd_Event {
    u32 a;          /* +0x00 */
    u32 hash;       /* +0x04 */
    u32 id;         /* +0x08 */
    int side;       /* +0x0C */
    u32 tick;       /* +0x10 */
    int source;     /* +0x14 */
    float f[3];     /* +0x18 */
    u8 b;           /* +0x24 */
    u32 g;          /* +0x28 */
    float w;        /* +0x2C */
} Q5sWorldFwd_Event; /* 0x30 */

typedef struct Q5sWorldFwd_Record {
    char pad_00[8];
    u32 key;        /* +0x08 */
    u32 id;         /* +0x0C */
    char pad_10[0x15];
    signed char flag_a; /* +0x25 */
    signed char flag_b;    /* +0x26 */
    char pad_27;
    u32 arg;        /* +0x28 */
} Q5sWorldFwd_Record;

typedef struct Q5sWorldFwd_Slot {
    void *object;   /* +0x00 */
    char pad_04[0x48];
    u32 id;         /* +0x4C */
} Q5sWorldFwd_Slot; /* 0x50 */

typedef struct Q5sWorldFwd_Table {
    char pad_00[0x2c];
    Q5sWorldFwd_Slot *first;  /* +0x2C */
    Q5sWorldFwd_Slot *last;   /* +0x30 */
} Q5sWorldFwd_Table;

typedef struct Q5sWorldFwd_Owner {
    char pad_00[0x20];
    Q5sWorldFwd_Table *table; /* +0x20 */
} Q5sWorldFwd_Owner;

typedef struct Q5sWorldFwd_Service Q5sWorldFwd_Service;
typedef struct Q5sWorldFwd_ServiceVt {
    void *s0[10];
    void (*handle)(Q5sWorldFwd_Service *self, u32 *key, void *object, int flag_a, u32 arg, int flag_b); /* +0x28 */
} Q5sWorldFwd_ServiceVt;
struct Q5sWorldFwd_Service { const Q5sWorldFwd_ServiceVt *vt; };

extern float g_ts4_event_value;
extern const float g_ts4_script_constants[];
extern Q5sWorldFwd_Service *ts4_find_service(u32 hash);
extern void ts4_if_call_seq_u32_lbl_88D45B1C_888DAEE8(Q5sWorldFwd_Owner *self, Q5sWorldFwd_Event *ev);

void ts4_world_forward_record_888DD560(Q5sWorldFwd_Owner *self, Q5sWorldFwd_Record *rec)
{
    u32 key = rec->key;
    int flag_a = rec->flag_a - '0' == 1;
    int flag_b = rec->flag_b - '0' == 1;
    u32 id = rec->id;
    u32 arg = rec->arg;
    Q5sWorldFwd_Slot *it = self->table->first;
    Q5sWorldFwd_Slot *end = self->table->last;
    Q5sWorldFwd_Service *svc;
    void *object;
    Q5sWorldFwd_Event ev;

    for (; end != it; it++) {
        if (id == it->id) {
            object = it->object;
            if (!object)
                return;
            svc = ts4_find_service(0x78DA910B);
            if (!svc)
                return;
            svc->vt->handle(svc, &key, object, flag_a, arg, flag_b);
            ev.id = 0;
            ev.side = -1;
            ev.tick = 0;
            ev.source = -1;
            ev.f[0] = g_ts4_event_value;
            ev.f[1] = g_ts4_event_value;
            ev.f[2] = g_ts4_event_value;
            ev.b = 0;
            ev.g = 0;
            ev.w = g_ts4_script_constants[0];
            ev.hash = 0x9C9C0A0B;
            ev.a = 0;
            if (key == 0x741A3EDC) {
                ev.side = 0;
                ev.id = 0xDA554856;
            } else if (key == 0x4ECD7183) {
                ev.side = 0;
                ev.id = 0x750B5A10;
            } else if (key == 0x031D0E4A) {
                ev.side = 1;
                ev.id = 0xDA554856;
            } else if (key == 0x39CA4115) {
                ev.side = 1;
                ev.id = 0x750B5A10;
            } else {
                return;
            }
            ts4_if_call_seq_u32_lbl_88D45B1C_888DAEE8(self, &ev);
            return;
        }
    }
}
