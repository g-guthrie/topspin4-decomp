/* File-system front end: prepend the mount root to a path and forward it (eng subsystem, Q5S round 3). */
#ifdef _MSC_VER
extern "C" char *strcpy(char *, const char *);
extern "C" char *strcat(char *, const char *);
#pragma intrinsic(strcpy, strcat)
#else
#include <string.h>
#endif

struct Ts4FsDevice {
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual void v08(); virtual void v09(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14();
    virtual void Open(const char *path);         /* slot 15 (+0x3C) */
};

struct Ts4FsMount {
    char pad_000[0x24];
    char root[0x200];                            /* +0x24 */
    Ts4FsDevice *dev;                            /* +0x224 */
};

/* 0x88613DF8: with a root set, a drive-qualified path ("X:\...") loses its first three characters. */
extern "C" void ts4_fs_mount_open_88613DF8(Ts4FsMount *m, const char *path)
{
    char buf[0x200];
    if (m->root[0] && path[1] == ':')
        path += 3;
    strcpy(buf, m->root);
    strcat(buf, path);
    m->dev->Open(buf);
}
