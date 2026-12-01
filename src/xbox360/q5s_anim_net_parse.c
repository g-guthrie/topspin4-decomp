/* HTTP-style response check for the timed network state (Swing_DLL.xex, plain route).
 * Same sender object as ts4_net_send_encrypted_8864D828 (q5s_anim_net_send.c); the response text sits in
 * the shared buffer lbl_88D42DF8. */
typedef unsigned int u32;
typedef unsigned char u8;

#ifdef _MSC_VER
extern int memcmp(const void *, const void *, unsigned int);
#pragma intrinsic(memcmp)
#else
#include <string.h>
#endif

typedef struct Q5sNetSender {
    u32 f0;
    int state;                /* +0x4 */
    int error;                /* +0x8 */
    u8 keep_len;              /* +0xC: nonzero = expect a 200 reply with a length header */
    u8 failed;                /* +0xD */
} Q5sNetSender;

extern char lbl_88D42DF8[];        /* send/receive buffer */
extern const char lbl_880F5A7C[];  /* 8-byte status line prefix */
extern const char lbl_880F5A88[];  /* 15-character length header name */
int ts4_addr_lbl_88C317A0_88567870(int c);                      /* isspace */
int ts4_tailcall_fn_88564B00_88564770(const char *s);           /* atoi */
char *fn_885646F8(const char *s, const char *sub);              /* strstr */

/* 0x8864D198: check the 8-byte status prefix and read the status code. With keep_len: code 200 is
 * required, the length header value goes to *out_len and the result is (length > 0). Without keep_len
 * the result is (code == 201). Bad prefix: 0. */
int ts4_net_parse_response_8864D198(Q5sNetSender *s, int *out_len)
{
    const char *p;
    int code;
    int n;
    if (memcmp(lbl_880F5A7C, lbl_88D42DF8, 8) != 0)
        return 0;
    p = lbl_88D42DF8 + 8;
    while (ts4_addr_lbl_88C317A0_88567870(*p))
        p++;
    code = ts4_tailcall_fn_88564B00_88564770(p);
    if (s->keep_len) {
        if (code != 200)
            return 0;
        p = fn_885646F8(lbl_88D42DF8, lbl_880F5A88);
        if (!p)
            return 0;
        p += 15;
        while (ts4_addr_lbl_88C317A0_88567870(*p))
            p++;
        n = ts4_tailcall_fn_88564B00_88564770(p);
        *out_len = n;
        return n > 0;
    }
    return code == 201;
}
