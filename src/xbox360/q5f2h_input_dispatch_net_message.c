/* Swing_DLL.xex 0x889123A0: dispatch a net message to the handler table (+8..+0xC, 0x28-byte entries keyed by
 * id). Returns 0 when no handler has the header id (+8). When the header's second id (+0x10) is 0x85A70C9C
 * the binding is removed (0x88912118); otherwise a reply message is built (0x889C6600), the handler fills it
 * and, when it returns true and the peer exists, the reply is sent and then released.
 * Codegen notes: both ids are one-word structs passed by value (reloaded from memory for the call; a plain
 * u32 reuses the compared register, 35..47 off). The reply writer local needs 12 bytes for the 0x90 frame
 * (only its first word is read here; the two trailing words are a size-only assumption). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct K { u32 v; } K;
typedef struct Out { u32 *p; u32 f4; u32 f8; } Out;
typedef struct Hdr { u32 f0, f4; K key; u32 fC; K f10; } Hdr;
typedef struct Peer { u32 f0; u32 f4; } Peer;
typedef struct Msg { Peer *peer; Hdr *hdr; } Msg;
typedef struct Self Self;
typedef struct Handler { u32 key; u8 (*fn)(Msg *m, Hdr **h, Out *out, Self *self); char p8[0x20]; } Handler;
struct Self { u32 f0, f4; Handler *first; Handler *last; };
extern void ts4_binding_remove_88912118(Self *self, Msg *m, K *key, u32 n);
extern void ts4_if_call_seq_u32_off4_889C6600(Out *out, K key, u32 a, K b);
extern void ts4_tailcall_NetDll_send_884F0350(u32 a, u32 *b, u32 c, u32 d);
extern void ts4_registry_dispatch_888860A0(void *p);
u32 ts4_input_dispatch_net_message_889123A0(Self *self, Msg *m)
{
    Handler *end = self->last;
    Handler *it = self->first;
    Hdr *h = m->hdr;
    K *key = &h->key;
    Out tmp;
    for (; it != end; ++it) {
        if (key->v == it->key) {
            if (h->f10.v == 0x85A70C9C) {
                ts4_binding_remove_88912118(self, m, key, h->fC);
                return 1;
            }
            ts4_if_call_seq_u32_off4_889C6600(&tmp, *key, h->fC, h->f10);
            if (it->fn(m, &m->hdr, &tmp, self)) {
                Peer *p = m->peer;
                if (p)
                    ts4_tailcall_NetDll_send_884F0350(p->f4, tmp.p, *tmp.p, 0);
            }
            if (tmp.p)
                ts4_registry_dispatch_888860A0(tmp.p);
            return 1;
        }
    }
    return 0;
}
