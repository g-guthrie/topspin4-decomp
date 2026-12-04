/* World replay/track state reset (Swing_DLL.xex, LTCG, /Oc). */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sWorldTrkReset_Vec3 { float x, y, z; };
struct Q5sWorldTrkReset_BitVec { u8 pad[0x14]; };
struct Q5sWorldTrkReset_Vec { void *alloc; Q5sWorldTrkReset_Vec3 *last; Q5sWorldTrkReset_Vec3 *cap; };
struct Q5sWorldTrkReset_Info { u8 pad[0x6c]; u32 count; };
struct Q5sWorldTrkReset_Owner { u8 pad[0x24]; Q5sWorldTrkReset_Info *info; };
struct Q5sWorldTrkReset_Entry { u8 pad[0x28]; u32 hash; int index; };
struct Q5sWorldTrkReset_Table { int off; int count; };
struct Q5sWorldTrkReset_Hdr { int off; };
struct Q5sWorldTrkReset_Params { u8 pad[0x38]; float time; int frames; };

extern "C" {
extern const float g_ts4_event_value;
void fn_8816FC28(Q5sWorldTrkReset_BitVec *v, u8 value);
void ts4_vector_realloc_insert_88280708(Q5sWorldTrkReset_Vec *v, Q5sWorldTrkReset_Vec3 *where, const Q5sWorldTrkReset_Vec3 *val, u32 n, u32 one);
}

struct Q5sWorldTrkReset_Self {
    void *vt;
    Q5sWorldTrkReset_Owner *owner;
    Q5sWorldTrkReset_BitVec bits[7];      /* 0x08 */
    Q5sWorldTrkReset_Vec va;              /* 0x94 */
    Q5sWorldTrkReset_Vec vb;              /* 0xa0 */
    u8 padac[0xcc - 0xac];
    Q5sWorldTrkReset_Entry *slots[(0x151c - 0xcc) / 4];
    float time;                      /* 0x151c */
    float frames;                    /* 0x1520 */
    u32 pad1524;
    int cur;                         /* 0x1528 */
    float t;                         /* 0x152c */
    u8 b0, b1;
};

static inline void q5s_push(Q5sWorldTrkReset_Vec *v, const Q5sWorldTrkReset_Vec3 &val)
{
    Q5sWorldTrkReset_Vec3 *p = v->last;
    if (p != v->cap) {
        if (p) *p = val;
        v->last++;
    } else {
        ts4_vector_realloc_insert_88280708(v, p, &val, 1, 1);
    }
}

extern "C" void ts4_world_track_reset_888D3020(Q5sWorldTrkReset_Self *self, Q5sWorldTrkReset_Hdr *hdr, Q5sWorldTrkReset_Params p)
{
    self->time = p.time;
    self->frames = (float)p.frames;
    self->b0 = 0;
    self->b1 = 0;
    self->cur = -1;
    float zero = g_ts4_event_value;
    self->t = zero;
    if ((int)self->owner->info->count != 0) {
        for (u32 i = 0; i < self->owner->info->count; i++) {
            fn_8816FC28(&self->bits[0], 1);
            fn_8816FC28(&self->bits[1], 0);
            fn_8816FC28(&self->bits[2], 0);
            fn_8816FC28(&self->bits[3], 0);
            fn_8816FC28(&self->bits[4], 0);
            fn_8816FC28(&self->bits[5], 0);
            fn_8816FC28(&self->bits[6], 0);
            Q5sWorldTrkReset_Vec3 a;
            a.x = zero; a.y = zero; a.z = zero;
            q5s_push(&self->va, a);
            Q5sWorldTrkReset_Vec3 b;
            b.x = zero; b.y = zero; b.z = zero;
            q5s_push(&self->vb, b);
        }
    }
    Q5sWorldTrkReset_Table *t = (Q5sWorldTrkReset_Table *)((char *)hdr + hdr->off + 0x1a0);
    Q5sWorldTrkReset_Entry *e = 0;
    if (t->off != -1) e = (Q5sWorldTrkReset_Entry *)((char *)t + t->off);
    Q5sWorldTrkReset_Entry *end = 0;
    if (t->off != -1) end = (Q5sWorldTrkReset_Entry *)((char *)t + t->off + t->count * 0x30);
    for (; e != end; e++) {
        if (e->hash == 0x2bef88de)
            self->slots[e->index] = e;
    }
}
