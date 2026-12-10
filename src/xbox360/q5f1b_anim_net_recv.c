/* Encrypted packet receive for the timed network state (Swing_DLL.xex 0x8864D910, 0x180 bytes, plain route).
 * Same sender object as ts4_net_send_encrypted_8864D828 (q5s_anim_net_send.c). Reads into the packet buffer
 * (+0x18) until the 16-bit length header and that many bytes are there, decrypts them into the shared buffer
 * and checks the reply. With keep_len the announced body length (+0x1c) must fit the body buffer (+0x24); the
 * bytes already received past the packet are copied to the body buffer (+0x20) and the state becomes 5 until
 * the body is complete. Errors: 2 = receive or reply failure, 5 = too long. Returns 0 on error. */
typedef unsigned int u32;
typedef unsigned short u16;
typedef unsigned char u8;

#ifdef _MSC_VER
extern void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif

typedef struct Q5f1bNetConn {
    u32 f0;
    u32 socket;               /* +0x4 */
} Q5f1bNetConn;

typedef struct Q5f1bNetSender {
    u32 f0;
    int state;                /* +0x4 */
    int error;                /* +0x8 */
    u8 keep_len;              /* +0xC */
    u8 failed;                /* +0xD */
    char pad_000e[2];
    u32 received;             /* +0x10: bytes in the packet buffer (then: body bytes) */
    int len;                  /* +0x14: packet payload byte count, 0 until the header is in */
    char *data;               /* +0x18: packet buffer */
    int body_len;             /* +0x1C: length announced by the reply */
    char *body;               /* +0x20: body buffer */
    int body_cap;             /* +0x24 */
    Q5f1bNetConn *conn;       /* +0x28 */
} Q5f1bNetSender;

extern char lbl_88D42DF8[];   /* decrypted reply buffer */
extern char lbl_88D42FF8[];   /* blowfish context */
void ts4_blowfish_decrypt_ecb_88605010(void *cipher, void *out, const void *in, int len);
int ts4_tailcall_NetDll_recv_884F0318(u32 sock, void *buf, int len, int flags);
u8 ts4_net_parse_response_8864D198(Q5f1bNetSender *s, int *out_len);

u8 ts4_net_recv_encrypted_8864D910(Q5f1bNetSender *s)
{
    int n = ts4_tailcall_NetDll_recv_884F0318(s->conn->socket, s->data + s->received, 0x200 - s->received, 0);
    if (n <= 0) {
        s->state = 0;
        s->error = 2;
        s->failed = 1;
        return 0;
    }
    s->received += n;
    if (s->len == 0) {
        u32 hdr;
        if (s->received < 2)
            goto pending;
        hdr = *(u16 *)s->data;
        if (hdr > 0x200) {
            s->state = 0;
            s->error = 5;
            s->failed = 1;
            return 0;
        }
        s->len = hdr;
    }
    if (s->received < (u32)s->len + 2)
        goto pending;
    ts4_blowfish_decrypt_ecb_88605010(lbl_88D42FF8, lbl_88D42DF8, s->data + 2, s->len);
    if (!ts4_net_parse_response_8864D198(s, &s->body_len)) {
        s->state = 0;
        s->error = 2;
        s->failed = 1;
        return 0;
    }
    if (s->keep_len) {
        int rest;
        if (s->body_len > s->body_cap) {
            s->state = 0;
            s->error = 5;
            s->failed = 1;
            return 0;
        }
        rest = s->received - s->len - 2;
        if (rest > 0)
            memcpy(s->body, s->data + s->len + 2, rest);
        s->received = rest;
        s->state = 5;
        if (rest == s->body_len) {
            s->error = 0;
            s->failed = 1;
            s->state = 0;
        }
        goto pending;
    }
    s->failed = 1;
    s->state = 0;
    s->error = 0;
pending:
    return 1;
}
