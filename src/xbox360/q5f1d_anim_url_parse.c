/* Net client: split an "http://host[:port]/path" URL into host, port and path (Swing_DLL.xex 0x8864D668,
 * 0x1c0 bytes). The URL is case-folded (0x88567730, tolower) into a zeroed 128-byte buffer and must start
 * with the 7-byte scheme text at lbl_880F5A74. The text up to the first '/' (0x88563500, strchr) is the
 * host (+0x2e); a ":port" suffix is parsed (0x88564770, atoi) into the short at +0x2c and cut off, with 80
 * as the default and as the replacement for 0. The rest is the path (+0xae). Returns 1 when both the host
 * and the path are non-empty. memset, memcmp and strlen are the intrinsics (the buffer clear is inline). */
typedef struct Q5f1dUrl {
    char pad0[0x2c];
    short port;
    char host[0x80];
    char path[0x80];
} Q5f1dUrl;
extern const char lbl_880F5A74[];
extern int ts4_if_fn_88567730(int c);
extern char *fn_88563500(const char *s, int c);
extern int ts4_tailcall_fn_88564B00_88564770(const char *s);
#ifdef _MSC_VER
extern void *memcpy(void *dst, const void *src, unsigned int n);
extern void *memset(void *dst, int c, unsigned int n);
extern int memcmp(const void *a, const void *b, unsigned int n);
extern unsigned int strlen(const char *s);
#pragma intrinsic(memcmp, strlen, memset)
#else
#include <string.h>
#endif

int ts4_url_parse_8864D668(Q5f1dUrl *self, const char *url)
{
    char buf[0x80];
    const char *p;
    char *path;
    char *colon;
    int len;

    memset(buf, 0, sizeof(buf));
    for (p = url; *p; p++) {
        buf[p - url] = (char)ts4_if_fn_88567730(*p);
    }
    if (memcmp(buf, lbl_880F5A74, 7) == 0) {
        path = fn_88563500(buf + 7, '/');
        if (path != 0) {
            len = path - (buf + 7);
            if (len != 0) {
                memcpy(self->host, buf + 7, len);
                self->host[len] = 0;
                colon = fn_88563500(self->host, ':');
                if (colon) {
                    self->port = (short)ts4_tailcall_fn_88564B00_88564770(colon + 1);
                    if (self->port == 0) {
                        self->port = 80;
                    }
                    *colon = 0;
                } else {
                    self->port = 80;
                }
                memset(self->path, 0, 0x80);
                memcpy(self->path, path, (int)strlen(path));
                if ((unsigned int)(int)strlen(self->host) != 0 && (unsigned int)(int)strlen(self->path) != 0) {
                    return 1;
                }
            }
        }
    }
    return 0;
}
