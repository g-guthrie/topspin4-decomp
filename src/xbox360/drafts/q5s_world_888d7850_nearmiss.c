/* nearmiss: 7 off with /DY=1 /DX=3 (0x888D7850, plain route; LTCG gives 19); blocker: register order of the four result loads - target loads x, body, y, z into r10, r9, r8, r7 and forms the name pointer in r11 (addi r11,r9,0x28); every source order (member-wise, struct copy, local copy, body local first/last) loads body first into r11; perm_auto 84 candidates no gain */
/* World body-hit snapshot (Swing_DLL.xex, LTCG, /Oc). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldHit_RelStr { int off; } Q5sWorldHit_RelStr;
typedef struct Q5sWorldHit_Body {
    u8 pad00[0x28];
    Q5sWorldHit_RelStr name;    /* self-relative, -1 = empty */
} Q5sWorldHit_Body;
typedef struct Q5sWorldHit_Pos { u32 x, y, z; } Q5sWorldHit_Pos;
typedef struct Q5sWorldHit_Result {
    Q5sWorldHit_Pos pos;
    Q5sWorldHit_Body *body;
    u32 w10;
    void *handle;
} Q5sWorldHit_Result;
typedef struct Q5sWorldHit_Self {
    u8 pad00[0xc];
    Q5sWorldHit_Pos pos;    /* +0x0c */
    char name[1];           /* +0x18 */
} Q5sWorldHit_Self;

extern void *lbl_88D4592C;
extern const char lbl_880C1320[];   /* "" */
u8 ts4_world_find_body_hit(void *o, u32 id, Q5sWorldHit_Result *out);
u8 ts4_world_hit_snapshot_888D7850(Q5sWorldHit_Self *self, u32 id);

static __inline const char *q5s_world_hit_relstr(Q5sWorldHit_RelStr *p)
{
    return p->off != -1 ? p->off + (char *)p : lbl_880C1320;
}

static __inline const char *q5s_world_hit_body_name(Q5sWorldHit_Body *b)
{
#if Y == 1
    return q5s_world_hit_relstr(&b->name);
#elif Y == 2
    Q5sWorldHit_RelStr *p = &b->name;
    int off = p->off;
    if (off != -1)
        return (char *)p + off;
    return lbl_880C1320;
#else
    return b->name.off != -1 ? b->name.off + (char *)&b->name : lbl_880C1320;
#endif
}

static __inline void q5s_world_hit_strcpy(char *d, const char *s)
{
    while ((*d++ = *s++) != 0) {
    }
}

static __inline u8 q5s_world_hit_find(u32 id, Q5sWorldHit_Result *out)
{
    return ts4_world_find_body_hit(lbl_88D4592C, id, out);
}

/* 0x888D7850: look the body hit up; on success keep its position and the body name */
u8 ts4_world_hit_snapshot_888D7850(Q5sWorldHit_Self *self, u32 id)
{
    Q5sWorldHit_Result r;
#if V == 1
    u8 ok;
    r.pos.x = 0; r.pos.y = 0; r.pos.z = 0;
    ok = 0;
    r.body = 0; r.w10 = 0; r.handle = 0;
#elif V == 2
    u8 ok;
    r.pos.x = 0; r.pos.y = 0; r.pos.z = 0; r.body = 0; r.w10 = 0; r.handle = 0;
    ok = 0;
#else
    u8 ok = 0;
    r.pos.x = 0; r.pos.y = 0; r.pos.z = 0; r.body = 0; r.w10 = 0; r.handle = 0;
#endif
#if W == 1
    if (q5s_world_hit_find(id, &r)) {
#elif W == 2
    void *volatile *g = &lbl_88D4592C;
    if (ts4_world_find_body_hit(*g, id, &r)) {
#else
    if (ts4_world_find_body_hit(lbl_88D4592C, id, &r)) {
#endif
#if X == 6
        Q5sWorldHit_Result h = r;
        Q5sWorldHit_Body *b = h.body;
        self->pos = h.pos;
#elif X == 7
        Q5sWorldHit_Result h = r;
        Q5sWorldHit_Body *b;
        self->pos = h.pos;
        b = h.body;
#elif X == 8
        Q5sWorldHit_Result *h = &r;
        Q5sWorldHit_Body *b;
        self->pos = h->pos;
        b = h->body;
#elif X == 2
        Q5sWorldHit_Body *b;
        self->pos.x = r.pos.x;
        b = r.body;
        self->pos.y = r.pos.y;
        self->pos.z = r.pos.z;
#elif X == 3
        Q5sWorldHit_Body *b;
        self->pos.x = r.pos.x;
        self->pos.y = r.pos.y;
        self->pos.z = r.pos.z;
        b = r.body;
#elif X == 4
        Q5sWorldHit_Body *b = r.body;
        self->pos.x = r.pos.x;
        self->pos.y = r.pos.y;
        self->pos.z = r.pos.z;
#elif X == 5
        Q5sWorldHit_Body *b;
        u32 x = r.pos.x;
        u32 y, z;
        b = r.body;
        y = r.pos.y;
        z = r.pos.z;
        self->pos.x = x;
        self->pos.y = y;
        self->pos.z = z;
#elif X == 1
        Q5sWorldHit_Body *b;
        self->pos = r.pos;
        b = r.body;
#else
        Q5sWorldHit_Body *b = r.body;
        self->pos = r.pos;
#endif
        q5s_world_hit_strcpy(self->name, q5s_world_hit_body_name(b));
        ok = 1;
    }
    return ok;
}
