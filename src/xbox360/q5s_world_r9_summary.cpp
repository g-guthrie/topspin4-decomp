/* 0x888CF488: summarise an object's 0x90-byte records into a state table: count the two special kinds
 * whose value is 0xA0BDE62E, and for every other record set the state byte of the table entry with the
 * record's id from its value hash. */
typedef unsigned int u32;
typedef unsigned char u8;

struct Q5sWorldSummary_Rec {
    char pad0[0x30];
    int id;          /* +0x30 */
    int unk34;
    u32 kind;        /* +0x38 */
    char pad3C[0x1C];
    u32 value;       /* +0x58 */
    char pad5C[0x34];
};

struct Q5sWorldSummary_Recs {
    volatile int off;
    int count;
    Q5sWorldSummary_Rec *begin()
    {
        int o = off;
        Q5sWorldSummary_Rec *p = 0;
        if (o != -1)
            p = (Q5sWorldSummary_Rec *)((char *)this + o);
        return p;
    }
    Q5sWorldSummary_Rec *end()
    {
        int o = off;
        Q5sWorldSummary_Rec *p = 0;
        if (o != -1)
            p = (Q5sWorldSummary_Rec *)((char *)this + o) + count;
        return p;
    }
};

struct Q5sWorldSummary_Data {
    char pad0[4];
    u8 flag4;                       /* +0x04 */
    char pad5[0x5B];
    Q5sWorldSummary_Recs recs;      /* +0x60 */
};

struct Q5sWorldSummary_Self {
    char pad0[0x1C];
    Q5sWorldSummary_Data *data;     /* +0x1C */
};

struct Q5sWorldSummary_Entry {
    u8 id;
    u8 state;
    u8 pad[2];
};

struct Q5sWorldSummary_Out {
    int off;
    int count;
    int unk8;
    u8 count_a;     /* +0x0C */
    u8 count_b;     /* +0x0D */
    u8 count_all;   /* +0x0E */
    u8 flag;        /* +0x0F */
    Q5sWorldSummary_Entry *at(int i) { return (Q5sWorldSummary_Entry *)((char *)this + off) + i; }
};

extern "C" void ts4_world_summarise_records_888CF488(Q5sWorldSummary_Self *self, Q5sWorldSummary_Out *out)
{
    out->flag = self->data->flag4;
    Q5sWorldSummary_Rec *it = self->data->recs.begin();
    Q5sWorldSummary_Rec *end = self->data->recs.end();
    int na = 0;
    int nb = 0;
    for (; it != end; ++it) {
        u32 value = it->value;
        if (it->kind == 0x45F80A27) {
            if (value == 0xA0BDE62E)
                ++nb;
        } else if (it->kind == 0x51B85A57) {
            if (value == 0xA0BDE62E)
                ++na;
        } else {
            int n = out->count;
            for (int i = 0; i < n; ++i) {
                if (out->at(i)->id == it->id) {
                    switch (value) {
                    case 0x3B16E1B5: out->at(i)->state = 1; break;
                    case 0x9927A641: out->at(i)->state = 2; break;
                    case 0xA0BDE62E: out->at(i)->state = 3; break;
                    case 0xED7ECDA7: out->at(i)->state = 0; break;
                    }
                    break;
                }
            }
        }
    }
    out->count_a = (u8)na;
    out->count_b = (u8)nb;
    out->count_all = (u8)(na + nb);
}
