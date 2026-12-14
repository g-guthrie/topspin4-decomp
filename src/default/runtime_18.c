/* default.xex. Error translation, file size, thread priority and block ranges. */
typedef unsigned long ts4_word;
typedef unsigned int u32;
typedef struct ErrEntry { u32 oscode; u32 errnocode; } ErrEntry;
typedef struct { ts4_word high; int size; ts4_word reserved[2]; } FileInfo;
typedef struct { char pad[0x35]; unsigned char flags; unsigned short index; } Block;
extern ErrEntry lbl_82030078[45];
extern char __imp_ExThreadObjectType[];
extern int ObReferenceObjectByHandle(ts4_word handle, ts4_word type, void *object);
extern void ObDereferenceObject(void *object);
extern int KeSetBasePriorityThread(void *thread, int priority);
extern ts4_word ts4d_tailcall_fn_8201D840_8201D908(ts4_word status);
extern ts4_word ts4d_tailcall_fn_8201D828_8201D4E8(ts4_word code);
extern ts4_word ts4d_if_get_u32_lbl_82030630_8201D898(ts4_word handle, ts4_word info);
extern ts4_word ts4d_if_call_seq_fn_82022478_82022820(ts4_word, ts4_word, ts4_word,
                                                     ts4_word, ts4_word, ts4_word);
extern void fn_8201ECF0(Block *blk, void *arg, unsigned int a);
extern void fn_8201EC48(void *ctx, unsigned int b, unsigned int c, unsigned int d);

int fn_820107E0(u32 oserr)
{
    u32 i;
    for (i = 0; i < 45; ++i) {
        if (oserr == lbl_82030078[i].oscode)
            return lbl_82030078[i].errnocode;
    }
    if (oserr >= 19 && oserr <= 36)
        return 13;
    if (oserr >= 188 && oserr <= 202)
        return 8;
    return 22;
}

int fn_820121C0(ts4_word handle, ts4_word *out)
{
    FileInfo st;
    int r;
    if ((int)ts4d_if_get_u32_lbl_82030630_8201D898(handle, (ts4_word)&st) != 0) {
        if (out != 0) *out = st.high;
        r = st.size;
        if (r == -1) {
            ts4d_tailcall_fn_8201D828_8201D4E8(0);
            r = st.size;
        }
    } else {
        r = -1;
    }
    return r;
}

int fn_8201D5D8(ts4_word handle, int prio)
{
    void *t;
    int p;
    int st = ObReferenceObjectByHandle(handle, *(ts4_word *)__imp_ExThreadObjectType, &t);
    if (st >= 0) {
        p = prio;
        if (p == 15) p = 16;
        else if (p == -15) p = -16;
        KeSetBasePriorityThread(t, p);
        ObDereferenceObject(t);
        return 1;
    }
    ts4d_tailcall_fn_8201D840_8201D908(st);
    return 0;
}

int fn_82022890(void *ctx, Block *blk, void *arg)
{
    unsigned int a, b, c, d;
    unsigned int off = blk->index * 64;
    int r = ts4d_if_call_seq_fn_82022478_82022820(
            (ts4_word)ctx, off, (ts4_word)&a, (ts4_word)&b, (ts4_word)&c, (ts4_word)&d);
    if (r >= 0) {
        fn_8201ECF0(blk, arg, a);
        blk->flags = (blk->flags & 0xCF) | 0x20;
        fn_8201EC48(ctx, b, c, d);
    }
    return r;
}

int fn_82022910(void *ctx, Block *blk)
{
    unsigned int a, b, c, d;
    int r;
    if (blk->flags & 0x20)
        return 0;
    {
        unsigned int off = blk->index * 64;
        r = ts4d_if_call_seq_fn_82022478_82022820(
            (ts4_word)ctx, off, (ts4_word)&a, (ts4_word)&b, (ts4_word)&c, (ts4_word)&d);
    }
    if (r >= 0) {
        blk->flags |= 0x20;
        fn_8201EC48(ctx, b, c, d);
    }
    return r;
}
