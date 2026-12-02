/* nmo5 2026-12-02: the header command (LTCG /Oc /DV=25, contexts flags(/Ob1):fam2_handle_forward.c + q5s_glue3_handle.cpp) now gives 71 off (size 0x150 vs 0x158; the by-value handle passing to 88923530 differs: ld r4 / rldicr), so a context changed since; not retried further. */
/* nearmiss: 5 off with /DV=25 (LTCG /Oc; context flags(/Ob1):fam2_handle_forward.c + q5s_glue3_handle.cpp, no pool primer); blocker: scheduler order of the item fill (target lwz key; stfs weight; lwz id; lwz count; lwz cap; stb used; stw key; cmpw; stw id) - 10 statement orders tried */
/* Swing animation: flatten the clip groups into the resolved pair table (Swing_DLL.xex, LTCG, /Oc). */
typedef unsigned int u32;
typedef unsigned char u8;

extern "C" const float g_ts4_event_value;   /* 0.0f */
extern "C" void *memcpy(void *, const void *, unsigned int);
#ifdef _MSC_VER
#pragma function(memcpy)
#endif

struct Q5sSwanFlat_Handle { void *o; u32 id; u32 x8; };

struct Q5sSwanFlat_Ids {            /* self-relative array of ids */
    int off;
    int count;
    u32 *begin() { u32 *p = 0; if (off != -1) p = (u32 *)((char *)this + off); return p; }
    u32 *end() { u32 *p = 0; if (off != -1) p = (u32 *)((char *)this + (count * 4 + off)); return p; }
};
struct Q5sSwanFlat_Group {          /* 0x10 */
    Q5sSwanFlat_Ids ids;
    u32 pad8;
    u32 key;
};
struct Q5sSwanFlat_Groups {         /* self-relative array of groups */
    volatile int off;
    int count;
    Q5sSwanFlat_Group *begin() { int o = off; Q5sSwanFlat_Group *p = 0; if (o != -1) p = (Q5sSwanFlat_Group *)((char *)this + o); return p; }
    Q5sSwanFlat_Group *end() { int o = off; Q5sSwanFlat_Group *p = 0; if (o != -1) p = (Q5sSwanFlat_Group *)((char *)this + (count * 16 + o)); return p; }
};
struct Q5sSwanFlat_Item {           /* 0x10 */
    u32 key;
    u32 id;
    float weight;
    u8 used;
#if V >= 10
    Q5sSwanFlat_Item() {}
#if V == 10 || V == 12
    Q5sSwanFlat_Item(u32 k, u32 i) : key(k), id(i), weight(0.0f), used(0) {}
#else
    Q5sSwanFlat_Item(u32 k, u32 i) { weight = 0.0f; used = 0; key = k; id = i; }
#endif
#endif
};
struct Q5sSwanFlat_Table {          /* self-relative, fixed capacity */
    int off;
    int count;
    int capacity;
#if P == 1
    void push(Q5sSwanFlat_Item it)
#else
    void push(const Q5sSwanFlat_Item &it)
#endif
    {
        if (count < capacity) {
            memcpy((char *)this + (count * 16 + off), &it, sizeof(Q5sSwanFlat_Item));
            count++;
        }
    }
};
struct Q5sSwanFlat_Set { char pad00[8]; Q5sSwanFlat_Groups groups; };
struct Q5sSwanFlat_Cfg { char pad00[0xc]; Q5sSwanFlat_Set *set; };
struct Q5sSwanFlat_Self {
    char pad00[0x24];
    Q5sSwanFlat_Table *table;   /* +0x24 */
    Q5sSwanFlat_Cfg *cfg;       /* +0x28 */
};

extern "C" Q5sSwanFlat_Handle *ts4_handle_forward_88610A48(Q5sSwanFlat_Handle *, Q5sSwanFlat_Handle *, u32 *);
extern "C" Q5sSwanFlat_Table *ts4_glue_handle_resolve_88923530(u32 pool, Q5sSwanFlat_Handle h, u32 hash);
extern "C" void ts4_swan_flatten_groups_886CB4C0(Q5sSwanFlat_Self *self, Q5sSwanFlat_Handle root);

/* 0x886CB4C0 */
void ts4_swan_flatten_groups_886CB4C0(Q5sSwanFlat_Self *self, Q5sSwanFlat_Handle root)
{
    u32 key = 0x8EA88F9F;
    Q5sSwanFlat_Handle h;
    ts4_handle_forward_88610A48(&h, &root, &key);
    Q5sSwanFlat_Table *table = ts4_glue_handle_resolve_88923530(h.x8, h, 0x07ABE33B);
    Q5sSwanFlat_Groups *groups = &self->cfg->set->groups;
    Q5sSwanFlat_Group *gend = groups->end();
    for (Q5sSwanFlat_Group *g = groups->begin(); g != gend; ++g) {
        u32 *iend = g->ids.end();
        for (u32 *id = g->ids.begin(); id != iend; ++id) {
#if V == 20 || V == 21 || V == 22 || V == 23 || V == 24 || V == 25 || V == 26 || V == 27 || V == 28 || V == 29 || V == 30
            Q5sSwanFlat_Item item;
            int n, cap;
#if V == 23
            u32 k = g->key;
            u32 v;
            item.weight = 0.0f;
            v = *id;
            n = table->count;
            cap = table->capacity;
            item.used = 0;
            item.key = k;
            item.id = v;
#elif V == 27
            u32 k = g->key;
            u32 v;
            bool room;
            item.weight = 0.0f;
            v = *id;
            n = table->count;
            cap = table->capacity;
            item.used = 0;
            item.key = k;
            room = n < cap;
            item.id = v;
#elif V == 28
            u32 k = g->key;
            u32 v = *id;
            bool room;
            item.weight = 0.0f;
            n = table->count;
            cap = table->capacity;
            item.used = 0;
            item.key = k;
            room = n < cap;
            item.id = v;
#elif V == 29 || V == 30
            u32 k = g->key;
            u32 v;
            item.weight = 0.0f;
            v = *id;
            n = table->count;
            cap = table->capacity;
            item.used = 0;
            item.key = k;
#elif V == 25
            u32 k = g->key;
            u32 v = *id;
            item.weight = 0.0f;
            n = table->count;
            cap = table->capacity;
            item.used = 0;
            item.key = k;
            item.id = v;
#elif V == 26
            u32 k = g->key;
            u32 v = *id;
            item.weight = 0.0f;
            item.used = 0;
            item.key = k;
            item.id = v;
            n = table->count;
            cap = table->capacity;
#elif V == 24
            item.weight = 0.0f;
            item.used = 0;
            n = table->count;
            cap = table->capacity;
            item.key = g->key;
            item.id = *id;
#elif V == 20
            item.key = g->key;
            item.weight = 0.0f;
            item.id = *id;
            n = table->count;
            cap = table->capacity;
            item.used = 0;
#elif V == 21
            n = table->count;
            cap = table->capacity;
            item.key = g->key;
            item.id = *id;
            item.weight = 0.0f;
            item.used = 0;
#else
            item.key = g->key;
            item.id = *id;
            n = table->count;
            cap = table->capacity;
            item.weight = 0.0f;
            item.used = 0;
#endif
#if V == 27 || V == 28
            if (room) {
#elif V == 29
            if (n < cap) {
                item.id = v;
                memcpy((char *)table + (n * 16 + table->off), &item, sizeof(Q5sSwanFlat_Item));
                table->count++;
            } else {
                item.id = v;
            }
            if (0) {
#elif V == 30
            if (n >= cap) {
                item.id = v;
                continue;
            }
            item.id = v;
            {
#else
            if (n < cap) {
#endif
                memcpy((char *)table + (n * 16 + table->off), &item, sizeof(Q5sSwanFlat_Item));
                table->count++;
            }
#elif V == 10 || V == 11
            table->push(Q5sSwanFlat_Item(g->key, *id));
#elif V == 12 || V == 13
            Q5sSwanFlat_Item item(g->key, *id);
            table->push(item);
#else
            Q5sSwanFlat_Item item;
#if V == 1
            item.weight = 0.0f;
            item.used = 0;
            item.key = g->key;
            item.id = *id;
#elif V == 2
            item.key = g->key;
            item.weight = 0.0f;
            item.id = *id;
            item.used = 0;
#elif V == 3
            u32 k = g->key;
            u32 v = *id;
            item.weight = 0.0f;
            item.used = 0;
            item.key = k;
            item.id = v;
#else
            item.key = g->key;
            item.id = *id;
            item.weight = 0.0f;
            item.used = 0;
#endif
            table->push(item);
#endif
        }
    }
    self->table = table;
}
