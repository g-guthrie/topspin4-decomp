/* default.xex. Wait for pending writes and reject short transfers. */
#ifdef _MSC_VER
typedef unsigned __int64 ts4_u64;
typedef __int64 ts4_s64;
#else
typedef unsigned long long ts4_u64;
typedef long long ts4_s64;
#endif
typedef unsigned long ts4_word;

extern char lbl_82030F4C[];
ts4_word NtWaitForSingleObjectEx();
ts4_word NtWriteFile();
ts4_word NtWriteFileGather();


ts4_word fn_8201F048(ts4_word file, ts4_word buffer, ts4_word size, ts4_u64 offset)
{
    ts4_word event, handle, writes, status;
    ts4_word io[2];
    volatile ts4_u64 position = offset;
    event = *(volatile ts4_word *)(file + 44);
    handle = *(volatile ts4_word *)(file + 40);
    writes = *(ts4_word *)(lbl_82030F4C + 8);
    *(ts4_word *)(lbl_82030F4C + 8) = writes + 1;
    status = NtWriteFile(handle, event, 0, 0, (ts4_word)io, buffer, size, (ts4_word)&position);
    if ((int)status == 0x103) {
        NtWaitForSingleObjectEx(event, 0, 0, 0);
        status = io[0];
    }
    if ((int)status >= 0 && size != io[1])
        status = 0xC0000185;
    return status;
}

ts4_word fn_8201F0E0(ts4_word file, ts4_word buffer, ts4_word size, ts4_u64 offset)
{
    ts4_word event, handle, writes, status;
    ts4_word io[2];
    volatile ts4_u64 position = offset;
    event = *(ts4_word *)(file + 44);
    writes = *(volatile ts4_word *)(lbl_82030F4C + 8);
    handle = *(ts4_word *)(file + 40);
    *(ts4_word *)(lbl_82030F4C + 8) = writes + 1;
    status = NtWriteFileGather(handle, event, 0, 0, (ts4_word)io, buffer, size, (ts4_word)&position);
    if ((int)status == 0x103) {
        NtWaitForSingleObjectEx(event, 0, 0, 0);
        status = io[0];
    }
    if ((int)status >= 0 && size != io[1])
        status = 0xC0000185;
    return status;
}
