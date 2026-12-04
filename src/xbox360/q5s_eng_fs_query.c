/*
 * Top Spin 4 (Xbox 360, Swing_DLL.xex): eng subsystem, Q5S round 3 (solver eng8).
 * Route: LTCG (/Oc). Spec: work/specs/Q5S/q5s_eng_fs_query.json. Same mount layout as q5s_eng_path_prefix.cpp.
 *
 * 0x88633E78: build "<root><path><pattern>" (a drive-qualified path "X:..." is taken as is; with no root the
 * path is dropped) with pattern defaulting to "*", and post a query request on the mount's queue.
 */
#ifdef _MSC_VER
extern char *strcpy(char *, const char *);
extern char *strcat(char *, const char *);
#pragma intrinsic(strcpy, strcat)
#else
#include <string.h>
#endif
typedef unsigned char u8;
typedef unsigned int u32;

typedef struct Ts4FsQueryMount {
    char pad_000[0x24];
    char root[0x200];                            /* +0x24 mount root ("" = none) */
    void *queue;                                 /* +0x224 I/O request queue */
} Ts4FsQueryMount;

extern const char lbl_880DD50C[];                 /* "*" */
u8 ts4_io_query_request_88630EE8(void *queue, const char *path, u32 arg);

u8 ts4_fs_mount_query_88633E78(Ts4FsQueryMount *m, const char *path, u32 arg, const char *ext)
{
    char buf[0x200];
    if (path[1] == ':') {
        strcpy(buf, path);
    } else if (m->root[0]) {
        strcpy(buf, m->root);
        strcat(buf, path);
    } else {
        buf[0] = 0;
    }
    if (ext && *ext)
        strcat(buf, ext);
    else
        strcat(buf, lbl_880DD50C);
    return ts4_io_query_request_88630EE8(m->queue, buf, arg);
}
