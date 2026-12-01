/* Swing_DLL.xex 0x88608AD0: extracts the directory part of a path: copies it, turns '/' into '\\',
   cuts at the last backslash and copies from the first backslash (only when a drive colon is
   present; else from the start) into out, bounded to 0x1FF characters. out is "" otherwise. */
#ifdef _MSC_VER
char *strcpy(char *, const char *);
#pragma intrinsic(strcpy)
#else
#include <string.h>
#endif

extern char *fn_885647D0(const char *s, int c);    /* CRT strrchr */
extern char *fn_88563500(const char *s, int c);    /* CRT strchr */

void ts4_path_dir_part_88608AD0(const char *path, char *out)
{
    char buf[0x200];
    char *p;
    char *last;
    char *first;
    *out = 0;
    if (*path == 0)
        return;
    strcpy(buf, path);
    for (p = buf; *p; p++)
        if (*p == '/')
            *p = '\\';
    last = fn_885647D0(buf, '\\');
    first = fn_88563500(buf, ':') ? fn_88563500(buf, '\\') : buf;
    if (last != first && last && first) {
        char *o = out;
        char *end = out + 0x1ff;
        *last = 0;
        while (o != end && *first)
            *o++ = *first++;
        *o = 0;
    }
}
