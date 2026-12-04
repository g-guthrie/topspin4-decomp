typedef unsigned int u32;

typedef struct Q5sBallWorldAlloc { u32 reserved; unsigned short size; } Q5sBallWorldAlloc;
typedef struct Q5sBallWorldVec { void **data; int count; int cap; } Q5sBallWorldVec;
typedef struct Q5sBallWorldBody { char pad_00[0x10]; void *shape; } Q5sBallWorldBody;

typedef struct Q5sBallWorldOwner {
    char pad_00[0x40];
    Q5sBallWorldBody **bodies_begin;   /* +0x40 */
    Q5sBallWorldBody **bodies_end;     /* +0x44 */
    char pad_48[4];
    char *world;                       /* +0x4C */
    char pad_50[4];
    void *sim;                         /* +0x54 */
} Q5sBallWorldOwner;

extern u32 lbl_88CAD338;
extern u32 lbl_88CACF08;
void *KeTlsGetValue(u32 index);
void ts4_if_call_seq_u32_off0_8841C4E0(void *mem, int size);
void ts4_get_u32_off0_8841C390(void *mem);
Q5sBallWorldAlloc *fn_8841A510(void *allocator, int size, int kind);
void fn_8841A590(void *allocator, void *object, u32 size, int kind);
char *fn_884A2D40(Q5sBallWorldAlloc *mem);
void ts4_call_seq_fn_884B34E0_884A2370(void);
void fn_884A2B80(char *world, void *shape);
void fn_8841C678(Q5sBallWorldVec *vec, int n);
void *fn_884E11B0(Q5sBallWorldAlloc *mem, Q5sBallWorldVec *worlds, int flags);
void fn_884DFC88(void *sim, int id);

/* 0x8887B458 */
void ts4_ball_world_create_8887B458(Q5sBallWorldOwner *self)
{
    void *mem = KeTlsGetValue(lbl_88CAD338);
    void *alloc;
    Q5sBallWorldAlloc *h;
    Q5sBallWorldBody **it;
    ts4_if_call_seq_u32_off0_8841C4E0(mem, 0x7D000);
    ts4_get_u32_off0_8841C390(mem);
    alloc = KeTlsGetValue(lbl_88CACF08);
    h = fn_8841A510(alloc, 0x84, 0x35);
    h->size = 0x84;
    self->world = fn_884A2D40(h);
    ts4_call_seq_fn_884B34E0_884A2370();
    for (it = self->bodies_begin; it != self->bodies_end; ++it) {
        Q5sBallWorldBody *b = *it;
        if (b) {
            char *w = self->world;
            void *volatile *ps = &b->shape;
            fn_884A2B80(w, *ps);
        }
    }
    if (self->world) {
        Q5sBallWorldVec v;
        void *w;
        int cap;
        v.data = 0;
        v.count = 0;
        v.cap = (int)0x80000000u;
        w = self->world + 8;
        if (v.count == (int)(v.cap & 0x3FFFFFFF)) fn_8841C678(&v, 4);
        v.data[v.count] = w;
        v.count = v.count + 1;
        alloc = KeTlsGetValue(lbl_88CACF08);
        h = fn_8841A510(alloc, 0x90, 0x35);
        h->size = 0x90;
        self->sim = fn_884E11B0(h, &v, 0);
        fn_884DFC88(self->sim, 0x61A9);
        if ((v.cap & (int)0x80000000u) == 0) {
            cap = v.cap;
            alloc = KeTlsGetValue(lbl_88CACF08);
            fn_8841A590(alloc, v.data, cap * 4, 0x17);
        }
    }
}
