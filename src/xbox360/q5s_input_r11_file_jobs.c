/* q5s input: async file job launchers (Swing_DLL.xex 0x88888968, 0x88888A80).
 * Each builds a job table of up to ten 512-byte file names with two words per file, registers it as the
 * service's current job, clears the result's done flag, drops the old worker handle from the thread table
 * and starts a worker thread on the table. */
typedef unsigned int u32;
typedef unsigned char u8;

/* One requested file: inline 512-byte string (0x20C bytes with its header), then two words. */
typedef struct Q5sInputFj_File {
    char name[0x20c];
    u32 arg0;                 /* +0x20C */
    u32 arg1;                 /* +0x210 */
} Q5sInputFj_File;
typedef struct Q5sInputFj_FileVec { Q5sInputFj_File *first; Q5sInputFj_File *last; } Q5sInputFj_FileVec;

typedef struct Q5sInputFj_Out { char pad[8]; u8 done; } Q5sInputFj_Out;
typedef struct Q5sInputFj_Svc {
    char pad[0x44];
    int worker;               /* +0x44 thread handle */
    int job;                  /* +0x48 current job table (tested as a signed word) */
    char pad4c;
    char label[1];            /* +0x4D */
} Q5sInputFj_Svc;

/* Job table made by ts4_str512_table_new_881A6100 (0x14D4 bytes) / _881A6000 (0x14D8 bytes). */
typedef struct Q5sInputFj_Job {
    Q5sInputFj_Svc *svc;
    Q5sInputFj_Out *out;
    u32 count;
    char names[10][0x20c];    /* +0x000C */
    u32 arg0[10];             /* +0x1484 */
    u32 arg1[10];             /* +0x14AC */
    char *label;              /* +0x14D4 (write job only) */
} Q5sInputFj_Job;

typedef struct Q5sInputFj_Slot { u32 h; int v; char pad[0x200]; } Q5sInputFj_Slot;

extern char lbl_880DEF64[];
extern char lbl_88D3EB60[];

void ts4_tsu_cleanup_end(void *p);
Q5sInputFj_Job *ts4_str512_table_new_881A6100(Q5sInputFj_Svc **svc, Q5sInputFj_Out **out);
Q5sInputFj_Job *ts4_str512_table_new_881A6000(Q5sInputFj_Svc **svc, Q5sInputFj_Out **out);
void ts4_byte_string_assign_881A52D8(char *dst, const char *src);
void ts4_if_get_u32_lbl_88C32048_8857A1E0(int h);
int ts4_loop_call_seq_fn_88563230_88884B20(void *fn, void *arg, void *name, u32 stack);
int ts4_read_files_88886BC0(void *job);
int ts4_write_files_retry_88886E60(void *job);

/* 0x88888968 */
void ts4_input_start_read_files_88888968(Q5sInputFj_Svc *s, Q5sInputFj_Out *o, Q5sInputFj_FileVec *files)
{
    Q5sInputFj_Out *out = o;
    Q5sInputFj_Svc *svc;
    Q5sInputFj_Job *job;
    Q5sInputFj_File *it, *end;
    u32 n;
    int h;
    if (s->job) ts4_tsu_cleanup_end((void *)(unsigned long)(u32)s->job);
    svc = s;
    job = ts4_str512_table_new_881A6100(&svc, &o);
    s->job = (int)(unsigned long)job;
    n = 0;
    end = files->last;
    for (it = files->first; end != it && n < 10; it++) {
        ts4_byte_string_assign_881A52D8(job->names[n], it->name);
        job->arg0[n] = it->arg0;
        job->arg1[n] = it->arg1;
        n++;
    }
    job->count = n;
    job->out = out;
    out->done = 0;
    h = s->worker;
    if (h != 0) {
        Q5sInputFj_Slot *e = (Q5sInputFj_Slot *)lbl_88D3EB60;
        do {
            if ((u32)h == e->h) { e->h = 0; e->v = 0; break; }
            e++;
        } while (e != (Q5sInputFj_Slot *)(lbl_88D3EB60 + 0x32c8));
        ts4_if_get_u32_lbl_88C32048_8857A1E0(h);
    }
    s->worker = ts4_loop_call_seq_fn_88563230_88884B20((void *)ts4_read_files_88886BC0, job, lbl_880DEF64, 0x20000);
}

/* 0x88888A80 */
void ts4_input_start_write_files_88888A80(Q5sInputFj_Svc *s, Q5sInputFj_Out *o, Q5sInputFj_FileVec *files)
{
    Q5sInputFj_Out *out = o;
    Q5sInputFj_Svc *svc;
    Q5sInputFj_Job *job;
    Q5sInputFj_File *it, *end;
    u32 n;
    int h;
    if (s->job) ts4_tsu_cleanup_end((void *)(unsigned long)(u32)s->job);
    svc = s;
    job = ts4_str512_table_new_881A6000(&svc, &o);
    s->job = (int)(unsigned long)job;
    job->label = s->label;
    n = 0;
    end = files->last;
    for (it = files->first; end != it && n < 10; it++) {
        ts4_byte_string_assign_881A52D8(job->names[n], it->name);
        job->arg0[n] = it->arg0;
        job->arg1[n] = it->arg1;
        n++;
    }
    job->count = n;
    job->out = out;
    out->done = 0;
    h = s->worker;
    if (h != 0) {
        Q5sInputFj_Slot *e = (Q5sInputFj_Slot *)lbl_88D3EB60;
        do {
            if ((u32)h == e->h) { e->h = 0; e->v = 0; break; }
            e++;
        } while (e != (Q5sInputFj_Slot *)(lbl_88D3EB60 + 0x32c8));
        ts4_if_get_u32_lbl_88C32048_8857A1E0(h);
    }
    s->worker = ts4_loop_call_seq_fn_88563230_88884B20((void *)ts4_write_files_retry_88886E60, job, lbl_880DEF64, 0x20000);
}
