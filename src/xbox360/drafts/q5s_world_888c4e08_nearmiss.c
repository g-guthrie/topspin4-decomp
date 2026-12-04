/* nearmiss: 38 off; the target keeps the group-table loads (lwz 0x220(tables), group->ids.off) inside the inner ctr loop and only hoists the entry table base, while our build hoists the whole group address out of the inner loop (and strength-reduces i*16 to an induction register). Tried offset-first rel helpers and an explicit id expression; the loop-invariant-load placement is the blocker.
 * check: fn_check_ltcg.py <abs> ts4_pick_group_888C4E08=0x888C4E08 --flags /Oc --context src/xbox360/pp1_pool_primer.c */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5W4Rel { int off; } Q5W4Rel;
typedef struct Q5W4Group { Q5W4Rel ids; char pad[0xc]; } Q5W4Group;          /* 0x10 */
typedef struct Q5W4Entry { char pad[0x18]; u32 hash; int owner; } Q5W4Entry; /* 0x20 */
typedef struct Q5W4Tables {
    char pad0[0x214];
    Q5W4Rel entries;   /* 0x214: Q5W4Entry[] */
    char pad1[8];
    Q5W4Rel groups;    /* 0x220: Q5W4Group[] */
} Q5W4Tables;
typedef struct Q5W4Picker {
    char pad0[0x23c];
    u8 single;         /* 0x23c */
    char pad1[4];
    u8 skip_unowned;   /* 0x241 */
    char pad2[2];
    int who;           /* 0x244 */
    int picked;        /* 0x248 */
    char pad3[8];
    Q5W4Tables *tables;/* 0x254 */
} Q5W4Picker;

static Q5W4Group *q5w4_group_at(Q5W4Rel *r, int i) { int o = r->off; return (Q5W4Group *)((char *)r + (i * 0x10 + o)); }
static int q5w4_id_at(Q5W4Rel *r, int j) { int o = r->off; return *(int *)((char *)r + (j * 4 + o)); }
static Q5W4Entry *q5w4_entry_at(Q5W4Rel *r, int k) { int o = r->off; return (Q5W4Entry *)((char *)r + (k * 0x20 + o)); }

void ts4_pick_group_888C4E08(Q5W4Picker *self)
{
    int picked = 0;
    int count = 0;
    int i;
    int n = (self->single == 0) + 1;
    for (i = 0; i < 2; i++) {
        int j;
        for (j = 0; j < n; j++) {
            Q5W4Tables *t = self->tables;
            Q5W4Entry *e = q5w4_entry_at(&t->entries, q5w4_id_at(&q5w4_group_at(&t->groups, i)->ids, j));
            if (e->hash == 0x64A3FAF1 && !(self->skip_unowned && e->owner == -1)) {
                count++;
                if (e->owner == self->who || count == 1)
                    picked = i;
            }
        }
    }
    self->picked = picked;
}
