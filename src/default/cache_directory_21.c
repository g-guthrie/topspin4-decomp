/* Open the cache directory with read or write access. Publish the
   returned handle only after the request succeeds. */
typedef unsigned long Word;
#ifdef _MSC_VER
typedef unsigned __int64 Size;
#else
typedef unsigned long long Size;
#endif
typedef struct { unsigned short length, capacity; char *buffer; } AnsiName;
typedef int (*OpenFile)(void *, Word, void *, void *, Size *, Word, Word, Word, Word);
extern char lbl_82001F74[];
extern volatile Word lbl_82030DD4;
void RtlInitAnsiString(AnsiName *, const char *);

int fn_820127B0(volatile Word *out, int write)
{
    struct {
        Word handle[2];
        AnsiName path;
        Size bytes;
        Word io[2];
        Word attributes[6];
    } frame;
    Word access;
    int status;

    RtlInitAnsiString(&frame.path, lbl_82001F74);
    frame.attributes[0] = (Word)-3;
    frame.attributes[2] = 64;
    frame.attributes[1] = (Word)&frame.path;
    frame.bytes = 65536;
    access = write ? 0x120116 : 0x120089;
    status = (*(volatile OpenFile *)(lbl_82030DD4 + 12))(
        frame.handle, access, frame.attributes, frame.io, &frame.bytes, 0, 0, 3, 8);
    if (status >= 0)
        *out = frame.handle[0];
    return status;
}
