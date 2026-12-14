/* Stack-sensitive call sequences. Keep adjacent fields in offset order. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;
typedef struct ts4_args2 { ts4_word w[2]; } ts4_args2;

void KeQuerySystemTime(ts4_word);
ts4_word NtClose();
ts4_word NtCreateFile();
void RtlInitAnsiString(ts4_word, ts4_word);
ts4_word fn_88578F88();
ts4_word fn_88579030();
ts4_word fn_885858D8();
ts4_word fn_88589A50();
ts4_word ts4_block_alloc_bind_commit_88589748();
ts4_word ts4_record_status();

/* Swing_DLL.xex 0x88576868: if_call_seq fn_88579030, u32@0x0, fn_88578F88, u64@0x0 */
ts4_word fn_88576868(int a0, ts4_word a1, ts4_word a2, ts4_word a3)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; } frame;
    ts4_word p4;

    ts4_word t3;
    ts4_word t1;
    ts4_word t2;

    if ((int)a0 != 0) {
        t3 = fn_88578F88((ts4_word)&frame.loc58[0], (ts4_word)a2, (ts4_word)a3);
        *(ts4_u64 *)((char *)(ts4_word)(a1) + 0) = (ts4_u64)*(ts4_u64 *)((char *)frame.loc58 + 0);
        p4 = (ts4_word)t3;
    } else {
        t1 = fn_88579030((ts4_word)&frame.loc50[0], (ts4_word)a2, (ts4_word)a3);
        t2 = frame.loc50[0];
        *(ts4_word *)((char *)(ts4_word)(a1) + 0) = (ts4_word)t2;
        p4 = (ts4_word)t1;
    }
    return p4;
}

/* Swing_DLL.xex 0x8857C5A0: if_call_seq RtlInitAnsiString, NtCreateFile, ts4_record_status, NtClose */
int fn_8857C5A0(const char *path, void *attributes)
{
    struct { ts4_word loc60[2]; ts4_word loc68[2]; ts4_word loc70[2]; ts4_word loc78[3]; } frame;
    ts4_word p6;

    int t2;
    ts4_word t4;

    (void)attributes;
    RtlInitAnsiString((ts4_word)&frame.loc68[0], (ts4_word)path);
    frame.loc78[0] = (ts4_word)-3;
    frame.loc78[2] = (ts4_word)64;
    frame.loc78[1] = (ts4_word)&frame.loc68[0];
    t2 = NtCreateFile((ts4_word)&frame.loc60[0], (ts4_word)((1048576) | 1), (ts4_word)&frame.loc78[0], (ts4_word)&frame.loc70[0], (ts4_word)0, (ts4_word)128, (ts4_word)3, (ts4_word)2, (ts4_word)16417);
    if ((int)t2 >= 0) {
        t4 = frame.loc60[0];
        NtClose((ts4_word)t4);
        p6 = (ts4_word)1;
    } else {
        ts4_record_status((ts4_word)t2);
        p6 = (ts4_word)0;
    }
    return p6;
}

/* Swing_DLL.xex 0x8858A040: if_call_seq u32@0x18, u32@0x1c, KeQuerySystemTime, fn_885858D8, u32@0x40, u32@0x44 */
ts4_word fn_8858A040(ts4_word a0, ts4_word a1, ts4_word a2)
{
    struct { ts4_word loc50[2]; ts4_word loc58[2]; } frame;
    ts4_word p6;

    ts4_word t3;
    int t4;
    ts4_word t5;

    *(ts4_word *)((char *)(ts4_word)(a1) + 24) = (ts4_word)0;
    *(ts4_word *)((char *)(ts4_word)(a1) + 28) = (ts4_word)0;
    KeQuerySystemTime((ts4_word)&frame.loc58[0]);
    fn_885858D8(*(ts4_args2 *)&frame.loc58[0], (ts4_word)&frame.loc50[0]);
    t3 = frame.loc50[0];
    *(ts4_word *)((char *)(ts4_word)(a1) + 64) = (ts4_word)t3;
    *(ts4_word *)((char *)(ts4_word)(a1) + 68) = (ts4_word)t3;
    t4 = fn_88589A50((ts4_word)a0, (ts4_word)a1, (ts4_word)a2, (ts4_word)0);
    p6 = (ts4_word)t4;
    if ((int)t4 >= 0) {
        t5 = ts4_block_alloc_bind_commit_88589748((ts4_word)a0, (ts4_word)a1, (ts4_word)0);
        p6 = (ts4_word)t5;
    }
    return p6;
}
