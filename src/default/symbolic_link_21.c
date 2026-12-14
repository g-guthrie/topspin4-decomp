/* Build an object-manager link from two formatted names and report success. */
typedef unsigned long ts4_word;
typedef struct {
    unsigned short length, capacity;
    char *buffer;
} AnsiString;

int _snprintf(char *, unsigned, const char *, ...);
void RtlInitAnsiString(AnsiString *, const char *);
int ObCreateSymbolicLink(AnsiString *, AnsiString *);

int fn_82024AA0(const char *link_format, ts4_word link_arg,
                const char *target_format, ts4_word target_arg, ts4_word *success)
{
    char link_name[64];
    AnsiString link;
    char target_name[64];
    AnsiString target;
    int status;

    _snprintf(link_name, sizeof(link_name), link_format, link_arg);
    RtlInitAnsiString(&link, link_name);
    _snprintf(target_name, sizeof(target_name), target_format, target_arg);
    RtlInitAnsiString(&target, target_name);
    status = ObCreateSymbolicLink(&link, &target);
    *success = status >= 0;
    return status;
}
