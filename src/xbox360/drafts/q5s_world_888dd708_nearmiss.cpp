/* nearmiss: 66 off, 3 real (0x888DD708, plain /Oc, any V); blocker: capacity test at 0x888DD764 - target keeps &owner->v in a register (addi r11,r11,0x2c; loads 0,8,4) and has a dead mr r6,r8 copy of begin; 25 source shapes (inline size/capacity, iterator structs, by-value copies, ranges) all fold the base and emit no copy; everything else is exact after the shift */
/* World name registry: remember a display name for an id (Swing_DLL.xex). */
typedef unsigned int u32;

struct Q5sWorldReg_Str {
    char *begin;
    char *end;
    char buf[64];
    char *limit;
};
struct Q5sWorldReg_Entry {
    Q5sWorldReg_Str s;
    u32 id;
};
struct Q5sWorldReg_Vec {
    Q5sWorldReg_Entry *begin;
    Q5sWorldReg_Entry *end;
    Q5sWorldReg_Entry *cap;
};
struct Q5sWorldReg_Owner {
    char pad00[0x2c];
    Q5sWorldReg_Vec v;
};
struct Q5sWorldReg_Self {
    char pad00[0x20];
    Q5sWorldReg_Owner *volatile owner;
};
struct Q5sWorldReg_Globals {
    char pad000[0x27c];
    u32 invalid_id;
};

extern "C" {
extern Q5sWorldReg_Globals *lbl_88D45B1C;
void *ts4_byte_string_assign_8815F510(void *dst, const void *src);
void *ts4_small_string64_ctor_88163990(void *self);
void *ts4_sbuf_ctor_881638C0(void *self, const char *text);
void ts4_vec_push_50_8817E358(Q5sWorldReg_Vec *v, Q5sWorldReg_Entry *x);
void ts4_world_register_name_888DD708(Q5sWorldReg_Self *self, u32 *id, const char *name);
}

static inline const char *q5s_world_reg_find(Q5sWorldReg_Owner *o, u32 *id)
{
    Q5sWorldReg_Entry *it = o->v.begin;
    Q5sWorldReg_Entry *end = o->v.end;
    for (; end != it; ++it) {
        if (*id == it->id)
            return it->s.begin;
    }
    return 0;
}

static inline void q5s_world_reg_pop_front(Q5sWorldReg_Vec *v)
{
    Q5sWorldReg_Entry *src = v->begin + 1;
    if (src != v->end) {
        int n;
        for (n = (int)(v->end - src); n > 0; --n) {
            ts4_byte_string_assign_8815F510(src - 1, src);
            src[-1].id = src->id;
            ++src;
        }
    }
    --v->end;
}

#if V >= 12
struct Q5sWorldReg_It {
    Q5sWorldReg_Entry *p;
    Q5sWorldReg_It(Q5sWorldReg_Entry *q) : p(q) {}
#if V == 13 || V == 15
    Q5sWorldReg_It(const Q5sWorldReg_It &o) : p(o.p) {}
#endif
};
#if V == 14 || V == 15
static inline int q5s_world_reg_dist(Q5sWorldReg_It a, Q5sWorldReg_It b) { return (int)(b.p - a.p); }
#else
static inline int q5s_world_reg_dist(const Q5sWorldReg_It &a, const Q5sWorldReg_It &b) { return (int)(b.p - a.p); }
#endif
static inline Q5sWorldReg_It q5s_world_reg_begin(const Q5sWorldReg_Vec *v) { return Q5sWorldReg_It(v->begin); }
static inline Q5sWorldReg_It q5s_world_reg_end(const Q5sWorldReg_Vec *v) { return Q5sWorldReg_It(v->end); }
static inline int q5s_world_reg_size(const Q5sWorldReg_Vec *v) { return q5s_world_reg_dist(q5s_world_reg_begin(v), q5s_world_reg_end(v)); }
static inline int q5s_world_reg_capacity(const Q5sWorldReg_Vec *v) { return q5s_world_reg_dist(q5s_world_reg_begin(v), Q5sWorldReg_It(v->cap)); }
#elif V >= 5
struct Q5sWorldReg_It { Q5sWorldReg_Entry *p; };
static inline Q5sWorldReg_It q5s_world_reg_begin(const Q5sWorldReg_Vec *v) { Q5sWorldReg_It i; i.p = v->begin; return i; }
#if V == 5
static inline int q5s_world_reg_size(const Q5sWorldReg_Vec *v) { return (int)(v->end - q5s_world_reg_begin(v).p); }
static inline int q5s_world_reg_capacity(const Q5sWorldReg_Vec *v) { return (int)(v->cap - q5s_world_reg_begin(v).p); }
#elif V == 6
static inline int q5s_world_reg_size(const Q5sWorldReg_Vec *v) { return (int)(v->end - v->begin); }
static inline int q5s_world_reg_capacity(const Q5sWorldReg_Vec *v) { return (int)(v->cap - q5s_world_reg_begin(v).p); }
#else
static inline int q5s_world_reg_size(const Q5sWorldReg_Vec *v) { const Q5sWorldReg_Entry *b = v->begin; return (int)(v->end - b); }
static inline int q5s_world_reg_capacity(const Q5sWorldReg_Vec *v) { const Q5sWorldReg_Entry *b = v->begin; return (int)(v->cap - b); }
#endif
#else
static inline int q5s_world_reg_size(const Q5sWorldReg_Vec *v)
{
    return (int)(v->end - v->begin);
}

static inline int q5s_world_reg_capacity(const Q5sWorldReg_Vec *v)
{
    return (int)(v->cap - v->begin);
}
#endif

static inline bool q5s_world_reg_full(Q5sWorldReg_Vec v)
{
    return (int)(v.end - v.begin) >= (int)(v.cap - v.begin);
}

struct Q5sWorldReg_Range { Q5sWorldReg_Entry *first, *last; };
static inline int q5s_world_reg_count(Q5sWorldReg_Range r) { return (int)(r.last - r.first); }
static inline bool q5s_world_reg_full2(const Q5sWorldReg_Vec *volatile v)
{
    return (int)(v->end - v->begin) >= (int)(v->cap - v->begin);
}

static inline u32 q5s_world_reg_len(const char *s)
{
    const char *p = s;
    while (*p++) {
    }
    return (u32)(p - s - 1);
}

void ts4_world_register_name_888DD708(Q5sWorldReg_Self *self, u32 *id, const char *name)
{
    if (q5s_world_reg_find(self->owner, id))
        return;
    {
        Q5sWorldReg_Vec *v = &self->owner->v;
#if V == 40
        Q5sWorldReg_Entry **w = (Q5sWorldReg_Entry **)v;
        if ((int)(w[1] - w[0]) >= (int)(w[2] - w[0]))
#elif V == 41
        Q5sWorldReg_Entry *b = v->begin;
        Q5sWorldReg_Entry *b2 = b;
        int c = (int)(v->cap - b);
        int n = (int)(v->end - b2);
        if (n >= c)
#elif V == 42
        Q5sWorldReg_Entry *b = v->begin;
        int c = (int)(v->cap - b);
        if (c <= (int)(v->end - b))
#elif V == 30
        Q5sWorldReg_Range rs, rc;
        rc.first = v->begin; rc.last = v->cap;
        rs.first = v->begin; rs.last = v->end;
        if (q5s_world_reg_count(rs) >= q5s_world_reg_count(rc))
#elif V == 31
        Q5sWorldReg_Range rs, rc;
        rs.first = v->begin; rs.last = v->end;
        rc.first = v->begin; rc.last = v->cap;
        if (q5s_world_reg_count(rs) >= q5s_world_reg_count(rc))
#elif V == 32
        Q5sWorldReg_Vec c = *v;
        Q5sWorldReg_Range rs, rc;
        rc.first = c.begin; rc.last = c.cap;
        rs.first = c.begin; rs.last = c.end;
        if (q5s_world_reg_count(rs) >= q5s_world_reg_count(rc))
#elif V == 33
        if (q5s_world_reg_full2(v))
#elif V == 20
        if (q5s_world_reg_full(*v))
#elif V == 21
        if (q5s_world_reg_full(self->owner->v))
#elif V == 22
        Q5sWorldReg_Vec *volatile w = v;
        if (q5s_world_reg_size(w) >= q5s_world_reg_capacity(w))
#elif V == 23
        Q5sWorldReg_Entry *b = v->begin, *c = v->cap, *e = v->end, *b2 = b;
        if ((int)(e - b2) >= (int)(c - b))
#elif V == 8
        if (((int)v->end - (int)v->begin) / 0x50 >= ((int)v->cap - (int)v->begin) / 0x50)
#elif V == 9
        Q5sWorldReg_Vec *w = v;
        if (q5s_world_reg_size(v) >= q5s_world_reg_capacity(w))
#elif V == 10
        u32 b = (u32)v->begin;
        if ((int)((u32)v->end - b) / 0x50 >= (int)((u32)v->cap - b) / 0x50)
#elif V == 11
        if ((u32)(v->end - v->begin) >= (u32)(v->cap - v->begin))
#elif V == 1 || V >= 5
        if (q5s_world_reg_size(v) >= q5s_world_reg_capacity(v))
#elif V == 2
        int c = q5s_world_reg_capacity(v);
        if (q5s_world_reg_size(v) >= c)
#elif V == 3
        Q5sWorldReg_Entry *b = v->begin;
        int c = (int)(v->cap - b);
        if ((int)(v->end - v->begin) >= c)
#elif V == 4
        if (!(q5s_world_reg_size(v) < q5s_world_reg_capacity(v)))
#else
        if ((int)(v->end - v->begin) >= (int)(v->cap - v->begin))
#endif
            q5s_world_reg_pop_front(&self->owner->v);
    }
    {
        Q5sWorldReg_Entry e;
        ts4_small_string64_ctor_88163990(&e.s);
        e.id = lbl_88D45B1C->invalid_id;
        if (q5s_world_reg_len(name) < (u32)(e.s.limit - e.s.begin - 1)) {
            Q5sWorldReg_Str tmp;
            e.id = *id;
            ts4_sbuf_ctor_881638C0(&tmp, name);
            ts4_byte_string_assign_8815F510(&e.s, &tmp);
            ts4_vec_push_50_8817E358(&self->owner->v, &e);
        }
    }
}
