/* Q5S eng r9: file-system accessor request execution (Swing_DLL.xex), plain route, no flags. */
typedef unsigned int u32;
typedef unsigned char u8;
struct Q5sEngIoText { char *p; u32 a, b; };
extern "C" {
void ts4_assign_formatted_text(Q5sEngIoText *dst, const char *src);
void ts4_if_call_seq_u32_off8_88160D30(void *list, Q5sEngIoText *t);
void ts4_destroy_owned_object(void *p);
}
struct Q5sEngIoStream {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18();
    virtual void seek(int pos, u32 origin);
    char pad04[0x11];
    u8 async;        /* 0x15 */
    char pad16[6];
    char name[4];    /* 0x1c */
};
struct Q5sEngIoHandle { Q5sEngIoStream *p; };
struct Q5sEngIoRequest {
    int status; u8 async; int op; char path[0x200];
    Q5sEngIoStream *result; void *event; u32 f214; u32 arg; u32 f21c; int f220; u32 f224; u32 mode; void *fs; u32 f230;
    u8 bresult; u32 f238;
};
struct Q5sEngIoQueue {
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0c();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1c();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2c();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3c();
    virtual Q5sEngIoHandle open(void *fs, const char *path, u32 mode, u8 async);
    virtual void v44();
    virtual u8 query(const char *path, u32 arg);
    virtual void v4c(); virtual void v50(); virtual void v54();
    virtual u32 read(u32 a, Q5sEngIoStream *s, u32 b, Q5sEngIoRequest *r);
    virtual u32 write(Q5sEngIoStream *s, int a, u32 b);
    char pad04[0x14bc];
    u32 open_count;    /* 0x14c0 */
    char names[0xc];   /* 0x14c4 */
    u8 log_names;      /* 0x14d0 */
    char pad14d1[7];
    u8 track;          /* 0x14d8 */
};
extern "C" void ts4_u32_vec_push_8861AA20(Q5sEngIoQueue *q, Q5sEngIoStream *s);

/* 0x8862E638: run one queued IO request on the accessor: 0 open (track, log name, count), 2 query, 1 seek+read, 3 write */
extern "C" void ts4_io_execute_request_8862E638(Q5sEngIoQueue *q, Q5sEngIoRequest *r)
{
    switch (r->op) {
    case 0: {
        Q5sEngIoHandle h = q->open(r->fs, r->path, r->mode, r->async);
        if (h.p) {
            if (q->track) ts4_u32_vec_push_8861AA20(q, h.p);
            if (q->log_names) {
                Q5sEngIoText t;
                ts4_assign_formatted_text(&t, h.p->name);
                ts4_if_call_seq_u32_off8_88160D30(q->names, &t);
                ts4_destroy_owned_object(t.p);
            }
            h.p->async = r->async;
            q->open_count++;
        }
        r->result = h.p;
        r->bresult = h.p != 0;
        break;
    }
    case 2:
        r->bresult = q->query(r->path, r->arg);
        break;
    case 1: {
        u32 a, b;
        Q5sEngIoStream *st;
        if (r->f220 > -1) r->result->seek(r->f220, r->f21c);
        a = r->f214;
        b = r->f224;
        st = r->result;
        r->f238 = q->read(a, st, b, r);
        r->bresult = 1;
        break;
    }
    case 3:
        r->f238 = q->write(r->result, r->f220, r->f21c);
        r->bresult = 1;
        break;
    }
}
