/* 0x881C6AF8: set a node's name (q5s_nmo28). While the node header is busy (bit 0x10 of the byte at +0x08)
 * the new name is passed as a temporary engine string to the header's callback (+0x10) with the byte set
 * to 10 for the duration of the call and restored after. Otherwise the old name (stored at +0x0C, or
 * behind the pointer at +0x0C when bit 0x20 is set) is freed, a copy of strlen+1 bytes is allocated with
 * request {1000, 0} and stored there, and bit 0 of the header word at +0x08 is set.
 * Route: ltcg, /Oc. Levers: the strlen intrinsic gives the `subi; clrrwi 0; addi` length; the saved byte
 * must be read through a volatile u8 into a u32 (`u8` keeps lwz r8 instead of r7 for the restore; a plain
 * read is merged with the test load). */
typedef unsigned int u32;
typedef unsigned char u8;
typedef struct Q5sNmo28SnObj Q5sNmo28SnObj;
typedef struct Q5sNmo28SnHdr {
    u32 w0;
    u32 w4;
    union { u8 b; signed char sb; u32 w; } flags;   /* +0x08 */
    char *name;                     /* +0x0c, or a pointer to the name slot when flags.b & 0x20 */
    void (*on_set)(Q5sNmo28SnObj *self, void *arg, char **text); /* +0x10 */
} Q5sNmo28SnHdr;
struct Q5sNmo28SnObj { Q5sNmo28SnHdr *hdr; };
extern void ts4_assign_text_from_c_string(char **s, const char *text);
extern void ts4_call_seq_u32_off0_8819AD80(char **s);
extern void ts4_handler_run_node_881992A8(void *a, void *p);
extern void *ts4_dispatch2_88199068(void *a, u32 size, void *req);
#ifdef _MSC_VER
extern unsigned int strlen(const char *s);
#pragma intrinsic(strlen)
#else
#include <string.h>
#endif
extern void ts4_copy_bytes(void *dst, const void *src, u32 n);

/* 0x881C6AF8 */
void ts4_node_set_name_881C6AF8(Q5sNmo28SnObj *self, const char **name, void *arg)
{
    Q5sNmo28SnHdr *h = self->hdr;
    char **slot;
    u32 len;
    u32 req[2];
    char *copy;
    if (h->flags.b & 0x10) {
        u32 saved = *(volatile u8 *)&h->flags.b;
        char *t;
        void (*fn)(Q5sNmo28SnObj *, void *, char **);
        h->flags.b = 10;
        fn = self->hdr->on_set;
        ts4_assign_text_from_c_string(&t, *name);
        fn(self, arg, &t);
        ts4_call_seq_u32_off0_8819AD80(&t);
        self->hdr->flags.b = (u8)saved;
        return;
    }
    slot = (h->flags.b & 0x20) ? (char **)h->name : &h->name;
    if (*slot)
        ts4_handler_run_node_881992A8(0, *slot);
    len = (u32)strlen(*name) + 1;
    req[0] = 1000;
    req[1] = 0;
    copy = (char *)ts4_dispatch2_88199068(0, len, req);
    ts4_copy_bytes(copy, *name, len);
    *slot = copy;
    self->hdr->flags.w |= 1;
}
