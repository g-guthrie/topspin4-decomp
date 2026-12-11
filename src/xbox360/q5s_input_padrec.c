/* Input/IO: lookups in the per-pad record of the signed-in pad (Swing_DLL.xex).
 * The pad record (ts4_pad_record_find_88614938) starts with a self-relative
 * array {offset, count} of 0x48-byte entries keyed by their first word. */
typedef unsigned int u32;

typedef struct Q5sPadEntry48 { u32 key; char pad4[0x44]; } Q5sPadEntry48;
typedef struct Q5sPadRec { int offset; u32 count; } Q5sPadRec;
typedef struct Q5sPadEngine { char pad[0x234]; void *modules; } Q5sPadEngine;
typedef struct Q5sPadOwner { char pad[0x1c]; int pad_index; } Q5sPadOwner;

extern Q5sPadEngine *lbl_88D45B1C;
void *ts4_pad_record_find_88614938(void *m, int pad);

static Q5sPadEntry48 *q5s_pad_begin(Q5sPadRec *r)
{
    Q5sPadEntry48 *b = 0;
    if (r->offset != -1)
        b = (Q5sPadEntry48 *)((char *)r + r->offset);
    return b;
}

static Q5sPadEntry48 *q5s_pad_end(Q5sPadRec *r)
{
    Q5sPadEntry48 *e = 0;
    if (r->offset != -1)
        e = (Q5sPadEntry48 *)((char *)r + r->offset) + r->count;
    return e;
}

static Q5sPadRec *q5s_pad_rec(Q5sPadOwner *owner)
{
    return (Q5sPadRec *)ts4_pad_record_find_88614938(lbl_88D45B1C->modules, owner->pad_index);
}

/* 0x88886548 (0xA0): entry with key `key` in the record of owner->pad_index, or 0. */
Q5sPadEntry48 *ts4_pad_entry_find_88886548(Q5sPadOwner *owner, u32 key)
{
    Q5sPadEntry48 *res = 0;
    Q5sPadEntry48 *end = q5s_pad_end(q5s_pad_rec(owner));
    Q5sPadEntry48 *it = q5s_pad_begin(q5s_pad_rec(owner));
    for (; end != it; it++)
        if (it->key == key) {
            res = it;
            break;
        }
    return res;
}
