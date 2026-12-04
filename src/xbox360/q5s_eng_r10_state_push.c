/* eng r10: push a new state record on a pooled state stack. */
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Q5sEngSpRec { u32 f00; u32 arg; u32 f08; u32 extra; int kind; u32 value; u32 f18; u8 flag; } Q5sEngSpRec;
typedef struct Q5sEngSpVec { Q5sEngSpRec **first; Q5sEngSpRec **last; Q5sEngSpRec **cap; } Q5sEngSpVec;
typedef struct Q5sEngSpStack {
    u32 f00;
    Q5sEngSpVec items;      /* +0x04 */
    u8 pool[0x1008];        /* +0x10 */
    Q5sEngSpRec *top;       /* +0x1018 */
    u32 value;              /* +0x101c */
} Q5sEngSpStack;

Q5sEngSpRec *ts4_if_call_seq_u32_off1000_882829A0(void *pool);
void ts4_u32_vec_push_back_881898E8(Q5sEngSpVec *v, Q5sEngSpRec **item);
void ts4_tsu_cleanup_end(void *p);

/* 0x88616058: allowed when the stack is empty or its top is of kind 2. */
int ts4_state_stack_push_kind2_88616058(Q5sEngSpStack *self)
{
    int ok = 0;
    Q5sEngSpRec *tmp = ts4_if_call_seq_u32_off1000_882829A0(self->pool);
    Q5sEngSpVec *v = &self->items;
    Q5sEngSpRec *rec = tmp;
    if (v->first == v->last || self->top->kind == 2) {
        u32 val = self->value;
        rec->kind = 2;
        rec->value = val;
        ts4_u32_vec_push_back_881898E8(v, &tmp);
        self->top = tmp;
        ok = 1;
    } else if (rec) {
        ts4_tsu_cleanup_end(rec);
    }
    return ok;
}

typedef struct Q5sEngSpTok { int type; u32 f04; u32 value; } Q5sEngSpTok;
typedef struct Q5sEngSpToks { Q5sEngSpTok *first; Q5sEngSpTok *last; u8 pad[0x818]; int index; } Q5sEngSpToks;

/* 0x88615F50: push a kind-7 record for the current token; a following token of type 0xE is consumed
   as its extra operand, any other following token is put back. */
int ts4_state_stack_push_kind7_88615F50(Q5sEngSpStack *self, Q5sEngSpToks *toks, Q5sEngSpTok *cur)
{
    Q5sEngSpRec *tmp = ts4_if_call_seq_u32_off1000_882829A0(self->pool);
    u32 arg = cur->value;
    Q5sEngSpTok *next = 0;
    toks->index++;
    if ((int)(toks->last - toks->first) > toks->index)
        next = &toks->first[toks->index];
    if (next && next->type == 0xe) {
        u32 val = self->value;
        u32 extra = next->value;
        tmp->kind = 7;
        tmp->value = val;
        tmp->arg = arg;
        tmp->flag = 1;
        tmp->extra = extra;
        ts4_u32_vec_push_back_881898E8(&self->items, &tmp);
        self->top = tmp;
        return 1;
    }
    {
        u32 val = self->value;
        tmp->kind = 7;
        tmp->value = val;
        tmp->arg = arg;
        ts4_u32_vec_push_back_881898E8(&self->items, &tmp);
        self->top = tmp;
    }
    if (next)
        toks->index--;
    return 1;
}
