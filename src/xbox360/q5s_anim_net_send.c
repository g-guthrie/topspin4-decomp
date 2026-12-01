/* Encrypted packet send for the timed network state (Swing_DLL.xex, plain route).
 * Caller: ts4_timed_state_step_8864DB28 (state 2). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sNetConn {
    u32 f0;
    u32 socket;               /* +0x4 */
} Q5sNetConn;

typedef struct Q5sNetSender {
    u32 f0;
    int state;                /* +0x4: 0 idle/failed, 3 sent, 4 sent (length cleared) */
    int error;                /* +0x8: 2 = send failed */
    u8 keep_len;              /* +0xC */
    u8 failed;                /* +0xD */
    char pad_000e[2];
    int f10;                  /* +0x10 */
    u32 len;                  /* +0x14: payload byte count */
    const void *data;         /* +0x18: plaintext payload */
    char pad_001c[0xC];
    Q5sNetConn *conn;         /* +0x28 */
} Q5sNetSender;

extern char lbl_88D42DF8[];   /* encrypted send buffer */
extern char lbl_88D42FF8[];   /* blowfish context */
void ts4_blowfish_encrypt_ecb_88605220(void *cipher, void *out, const void *in, int len);
int ts4_tailcall_NetDll_send_884F0350(u32 sock, const void *buf, int len, int flags);

/* 0x8864D828: encrypt the payload, send a 16-bit length header and then the ciphertext.
 * Success: state 3 (or 4 with len cleared when keep_len), f10 = 0, returns 1.
 * Failure of either send: state 0, error 2, failed = 1, returns 0. */
u8 ts4_net_send_encrypted_8864D828(Q5sNetSender *s)
{
    unsigned short hdr;
    ts4_blowfish_encrypt_ecb_88605220(lbl_88D42FF8, lbl_88D42DF8, s->data, s->len);
    hdr = (unsigned short)s->len;
    if ((u32)ts4_tailcall_NetDll_send_884F0350(s->conn->socket, &hdr, 2, 0) != 2) {
        s->state = 0;
        s->error = 2;
        s->failed = 1;
        return 0;
    }
    if (ts4_tailcall_NetDll_send_884F0350(s->conn->socket, lbl_88D42DF8, s->len, 0) != (int)s->len) {
        s->state = 0;
        s->error = 2;
        s->failed = 1;
        return 0;
    }
    if (!s->keep_len) {
        s->state = 3;
    } else {
        s->state = 4;
        s->len = 0;
    }
    s->f10 = 0;
    return 1;
}
