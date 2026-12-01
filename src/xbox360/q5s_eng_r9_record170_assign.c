/* Q5S eng r9: member-wise assignment of a 0x170-byte record (Swing_DLL.xex), plain route, no flags. */
#include "ts4_vector.h"
#ifdef _MSC_VER
void *memcpy(void *, const void *, unsigned int);
#else
#include <string.h>
#endif
typedef struct Q5sEngCfgHead { long long q[8]; } Q5sEngCfgHead;
typedef struct Q5sEngCfgBlock { int w[0x2c]; } Q5sEngCfgBlock;
typedef struct Q5sEngCfgTail { int w[9]; } Q5sEngCfgTail;
typedef struct Q5sEngCfgLine { __vector4 a, b; } Q5sEngCfgLine;
static __inline void q5s_cfg_line_copy(Q5sEngCfgLine *d, const Q5sEngCfgLine *s) { d->a = s->a; d->b = s->b; }
typedef struct Q5sEngCfg {
    Q5sEngCfgHead head;       /* 0x000 */
    Q5sEngCfgBlock block;     /* 0x040 */
    float f0f0;
    int f0f4;
    float f0f8;
    unsigned char b0fc, b0fd, b0fe, b0ff;
    int f100;
    unsigned char b104[12];
    Q5sEngCfgLine line;       /* 0x110 */
    float f130;
    unsigned char b134, b135, b136, b137;
    int f138;
    unsigned char b13c, b13d, b13e, b13f;
    Q5sEngCfgTail tail;       /* 0x140 */
    unsigned char b164[12];
} Q5sEngCfg;

/* 0x88269A28: operator= of a 0x170-byte record: 0x40 head as doublewords, 0xb0 block by memcpy, scalar and byte members one by one, a two-vector line through its own copy, a nine-word tail; returns dst. */
Q5sEngCfg *ts4_record170_assign_88269A28(Q5sEngCfg *d, const Q5sEngCfg *s)
{
    d->head = s->head;
    d->block = s->block;
    d->f0f0 = s->f0f0;
    d->f0f4 = s->f0f4;
    d->f0f8 = s->f0f8;
    d->b0fc = s->b0fc; d->b0fd = s->b0fd; d->b0fe = s->b0fe; d->b0ff = s->b0ff;
    d->f100 = s->f100;
    d->b104[0] = s->b104[0]; d->b104[1] = s->b104[1]; d->b104[2] = s->b104[2]; d->b104[3] = s->b104[3];
    d->b104[4] = s->b104[4]; d->b104[5] = s->b104[5]; d->b104[6] = s->b104[6]; d->b104[7] = s->b104[7];
    d->b104[8] = s->b104[8]; d->b104[9] = s->b104[9]; d->b104[10] = s->b104[10]; d->b104[11] = s->b104[11];
    q5s_cfg_line_copy(&d->line, &s->line);
    d->f130 = s->f130;
    d->b134 = s->b134; d->b135 = s->b135; d->b136 = s->b136; d->b137 = s->b137;
    d->f138 = s->f138;
    d->b13c = s->b13c; d->b13d = s->b13d; d->b13e = s->b13e; d->b13f = s->b13f;
    d->tail = s->tail;
    d->b164[0] = s->b164[0]; d->b164[1] = s->b164[1]; d->b164[2] = s->b164[2]; d->b164[3] = s->b164[3];
    d->b164[4] = s->b164[4]; d->b164[5] = s->b164[5]; d->b164[6] = s->b164[6]; d->b164[7] = s->b164[7];
    d->b164[8] = s->b164[8]; d->b164[9] = s->b164[9]; d->b164[10] = s->b164[10]; d->b164[11] = s->b164[11];
    return d;
}
