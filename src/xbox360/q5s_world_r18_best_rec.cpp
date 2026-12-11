/* Swing_DLL.xex (world): fetch the 0x30-byte records of the owner's table (0x88871108) and copy into `out` the one
 * with id *key and the highest priority not below `min_prio`; returns whether one was found. */
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" const float g_ts4_event_value;

struct Q5sWorldBp_Rec {
    u32 w0;
    u32 id;                     /* +0x04 */
    u32 w2;
    u32 w3;
    int prio;                   /* +0x10 */
    u32 w5;
    float f0, f1, f2;           /* +0x18 */
    u8 b0, b1, b2, b3;          /* +0x24 */
    u32 w6;                     /* +0x28 */
    float f3;                   /* +0x2C */
    void Init() {
        w0 = 0; id = 0; w2 = 0; w3 = 0xFFFFFFFFu; prio = 0; w5 = 0xFFFFFFFFu;
        f0 = g_ts4_event_value; f1 = g_ts4_event_value; f2 = g_ts4_event_value;
        b0 = 0; w6 = 0; f3 = 1.0f;
    }
    Q5sWorldBp_Rec &operator=(const Q5sWorldBp_Rec &o) {
        w0 = o.w0; id = o.id; w2 = o.w2; w3 = o.w3; prio = o.prio; w5 = o.w5;
        f0 = o.f0; f1 = o.f1; f2 = o.f2;
        b0 = o.b0; b1 = o.b1; b2 = o.b2; b3 = o.b3;
        w6 = o.w6; f3 = o.f3;
        return *this;
    }
};

extern "C" void ts4_destroy_owned_object(void *p);

struct Q5sWorldBp_Vec {
    Q5sWorldBp_Rec *first, *last, *end;
    Q5sWorldBp_Vec() : first(0), last(0), end(0) {}
    ~Q5sWorldBp_Vec() { if (first) ts4_destroy_owned_object(first); }
};

extern "C" u32 ts4_if_call_seq_u32_off4_88871108(void *table, u32 index, Q5sWorldBp_Vec *out);

struct Q5sWorldBp_Owner { char pad00[0x1c]; void *table; };

/* 0x888DD0F8 */
extern "C" bool ts4_world_find_best_rec_888DD0F8(Q5sWorldBp_Owner *self, Q5sWorldBp_Rec *out, const u32 *key, int min_prio)
{
    out->Init();
    Q5sWorldBp_Vec recs;
    bool found = false;
    u32 n = ts4_if_call_seq_u32_off4_88871108(self->table, 0, &recs);
    if (n != 0)
    for (u32 i = 0; i < n; i++) {
        Q5sWorldBp_Rec *r = &recs.first[i];
        if (r->id == *key && r->prio >= min_prio && (!found || out->prio < r->prio)) {
            *out = *r;
            found = true;
        }
    }
    return found;
}
