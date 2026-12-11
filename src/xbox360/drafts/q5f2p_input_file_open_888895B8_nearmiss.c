/* nearmiss: 120 off, size 0x278 vs 0x28c (perm not run; 3 hand variants); plain route, --flags /Oc.
 * Blockers: (1) the target loads lbl_88D45B1C separately inside each raw/non-raw arm (lis r31 / lis r28)
 * and uses 9 saved registers; MSVC hoists the lis + the ->host load above the `raw` test here whatever the
 * arm starts with (if/else with duplicated bodies, a __forceinline open_retry helper: both hoist);
 * (2) block layout: the target puts the object-construction tail between the two arms and each arm's
 * `tries >= 5` exit (stw handle; cmpwi -1; bne; takeover call) after it, the second arm falling out of the
 * function end with the noreturn call. Right already: flag decode, both open calls, the retry loop body,
 * the path copy loop. ts4_pub_takeover_main_thread_88906EE8 must be noreturn (no code follows its bl). */
/* 0x888895B8 (input): open a file through the platform file ops (read/write access from flags bits 0/1,
 * share-read, open-existing), retrying up to four times on the engine's own volume, and wrap the handle
 * in a new 0x270-byte file object that keeps a copy of the path. */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5f2pFoOps {
    void *slot00[4];
    int (*open)(const char *path, u32 access, u32 share, void *security, u32 disposition, u32 attributes, void *tmpl); /* +0x10 */
} Q5f2pFoOps;
typedef struct Q5f2pFoHost { char pad00[0x2af0]; Q5f2pFoOps ops; } Q5f2pFoHost;
typedef struct Q5f2pFoEngine {
    char pad00[0x220];
    u32 volume;            /* +0x220 */
    char pad224[0x84];
    u8 retry_enabled;      /* +0x2a8 */
    char pad2a9[0x23];
    Q5f2pFoHost *host;     /* +0x2cc */
} Q5f2pFoEngine;
typedef struct Q5f2pFoFile { char pad00[0x1c]; char path[0x200]; } Q5f2pFoFile;
typedef struct Q5f2pFoRef { Q5f2pFoFile *file; } Q5f2pFoRef;

extern Q5f2pFoEngine *lbl_88D45B1C;
extern Q5f2pFoOps lbl_88C6BE68;
extern Q5f2pFoOps *ts4_if_get_u32_lbl_88D45B1C_888849D8(void);
extern Q5f2pFoFile *ts4_if_call_seq_u32_lbl_88D45B38_881A6200(void **owner, u32 *volume, int *flags, int *handle);
#ifdef _MSC_VER
__declspec(noreturn)
#endif
extern void ts4_pub_takeover_main_thread_88906EE8(int mode, u32 a, u32 b, u32 c, u32 d);

static __inline Q5f2pFoOps *q5f2p_fo_ops(void)
{
    Q5f2pFoHost *host = lbl_88D45B1C->host;
    if (host == 0)
        return &lbl_88C6BE68;
    return &host->ops;
}

static __inline void q5f2p_fo_copy(char *d, const char *s, u32 n)
{
    char *end = d + n - 1;
    int off = (int)(s - d);
    for (; d != end; d++) {
        char c = d[off];
        if (c == 0)
            break;
        *d = c;
    }
    *d = 0;
}

Q5f2pFoRef *ts4_input_file_open_888895B8(Q5f2pFoRef *out, void *owner, u32 volume, const char *path, int flags, u8 raw)
{
    u32 access;
    u32 attributes;
    u32 vol = volume;
    int handle;
    int h;
    void *own;
    Q5f2pFoFile *file;
    u32 tries;
    out->file = 0;
    access = 0;
    if (flags & 1)
        access = 0x80000000u;
    if (flags & 2)
        access |= 0x40000000u;
    attributes = (flags & 1) ? 0x20000000u : 0;
    if (!raw) {
        h = q5f2p_fo_ops()->open(path, access, 1, 0, 3, attributes, 0);
        handle = h;
        if (h == -1) {
            if (!lbl_88D45B1C->retry_enabled || vol != lbl_88D45B1C->volume)
                return out;
            tries = 0;
            do {
                if (++tries >= 5)
                    break;
                h = ts4_if_get_u32_lbl_88D45B1C_888849D8()->open(path, access, 1, 0, 3, attributes, 0);
            } while (h == -1);
            handle = h;
            if (h == -1)
                ts4_pub_takeover_main_thread_88906EE8(0, 0, 0, 0, 0);
        }
    } else {
        u32 attr2 = attributes | 0x40000000u;
        h = q5f2p_fo_ops()->open(path, access, 1, 0, 3, attr2, 0);
        handle = h;
        if (h == -1) {
            if (!lbl_88D45B1C->retry_enabled || vol != lbl_88D45B1C->volume)
                return out;
            tries = 0;
            do {
                if (++tries >= 5)
                    break;
                h = ts4_if_get_u32_lbl_88D45B1C_888849D8()->open(path, access, 1, 0, 3, attr2, 0);
            } while (h == -1);
            handle = h;
            if (h == -1)
                ts4_pub_takeover_main_thread_88906EE8(0, 0, 0, 0, 0);
        }
    }
    own = owner;
    file = ts4_if_call_seq_u32_lbl_88D45B38_881A6200(&own, &volume, &flags, &handle);
    out->file = file;
    q5f2p_fo_copy(file->path, path, 0x200);
    return out;
}
