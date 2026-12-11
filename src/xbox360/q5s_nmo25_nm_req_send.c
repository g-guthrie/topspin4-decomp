/* Build a 0x48-byte request record on the stack and queue it through
 * fn_88202488(lbl_88D41FC4->q, &r):
 *  - 0x887BD430: time stamp, ids and the object's name string; marks the object as sent.
 *  - 0x887BD680: fixed hash ids, a constant text and four words plus a byte from the object.
 * Route: ltcg, /Oc.
 * Names stay fn_: d2e_generated_calls_886FC0A8.c and fk2_006.c call fn_887BD430.
 * Lever: the record must be exactly 0x48 bytes (fields through +0x35, then
 * padding) to get the target's 0xC0 frame and slot layout. */
#include "fam4_refstr.h"

typedef unsigned int q5s_nmo25_rs_u32;
typedef unsigned char q5s_nmo25_rs_u8;

typedef struct Q5sNmo25RsReq {
    q5s_nmo25_rs_u32 a0, a4, a8, ac, a10, a14, a18, a1c, a20, a24, a28;
    char *text;                         /* +0x2C */
    q5s_nmo25_rs_u32 a30;
    q5s_nmo25_rs_u8 b34, b35, b36;
    q5s_nmo25_rs_u8 pad37[0x48 - 0x37];
} Q5sNmo25RsReq;
typedef struct Q5sNmo25RsInfo {
    q5s_nmo25_rs_u32 pad0;
    q5s_nmo25_rs_u32 stamp;             /* +0x04 */
    char pad8[0x14 - 8];
    q5s_nmo25_rs_u32 x14, x18;          /* +0x14, +0x18 */
} Q5sNmo25RsInfo;
typedef struct Q5sNmo25RsSelf {
    char pad[0x10];
    q5s_nmo25_rs_u32 x10;               /* +0x10 */
    char pad14[0x2c - 0x14];
    Q5sNmo25RsInfo *info;               /* +0x2C */
    char name[0xc4 - 0x30];             /* +0x30 */
    q5s_nmo25_rs_u8 sent;               /* +0xC4 */
} Q5sNmo25RsSelf;
typedef struct Q5sNmo25RsSrc {
    char pad[0x10];
    q5s_nmo25_rs_u32 x10;               /* +0x10 */
    char pad14[0xac - 0x14];
    q5s_nmo25_rs_u32 xac, xb0, xb4, xb8; /* +0xAC..+0xB8 */
    q5s_nmo25_rs_u8 xbc;                /* +0xBC */
    char padbd[3];
    q5s_nmo25_rs_u32 xc0;               /* +0xC0 */
} Q5sNmo25RsSrc;
typedef struct Q5sNmo25RsG { char pad[0x27c]; q5s_nmo25_rs_u32 x27c; } Q5sNmo25RsG;
typedef struct Q5sNmo25RsM { char pad[0x6c]; void *q; } Q5sNmo25RsM;

extern Q5sNmo25RsG *lbl_88D45B1C;
extern Q5sNmo25RsM *lbl_88D41FC4;
extern void ts4_set_u32_off0_882014E0(Q5sNmo25RsReq *r);
extern q5s_nmo25_rs_u32 ts4_get_u32__imp_KeTimeStampBundle_8857B830(void);
extern const char lbl_880EACF0[];
extern void ts4_loop_call_seq_u8_off0_8819B148(char **dst, const void *src);
extern void fn_88202488(void *q, Q5sNmo25RsReq *r);

/* 0x887BD430 */
void fn_887BD430(Q5sNmo25RsSelf *self)
{
    Q5sNmo25RsReq r;
    ts4_set_u32_off0_882014E0(&r);
    self->info->stamp = ts4_get_u32__imp_KeTimeStampBundle_8857B830();
    r.a0 = self->info->x14;
    r.a4 = self->info->x18;
    r.a8 = lbl_88D45B1C->x27c;
    r.ac = 0;
    r.a10 = lbl_88D45B1C->x27c;
    r.a28 = 0;
    r.a24 = 0x1DE47349;
    ts4_loop_call_seq_u8_off0_8819B148(&r.text, self->name);
    r.a30 = self->x10;
    r.b34 = 0;
    r.a20 = 0;
    r.b35 = 1;
    fn_88202488(lbl_88D41FC4->q, &r);
    self->sent = 1;
    ts4_str_release(r.text);
}

/* 0x887BD680 */
void fn_887BD680(Q5sNmo25RsSrc *self)
{
    Q5sNmo25RsReq r;
    ts4_set_u32_off0_882014E0(&r);
    r.a10 = 0x2888D62B;
    r.a24 = 0x2888D62B;
    r.a0 = 0xF13EBA2C;
    r.a8 = 0xDFA2AFF1;
    r.ac = 0;
    r.a4 = self->xac;
    r.a28 = self->xc0;
    ts4_loop_call_seq_u8_off0_8819B148(&r.text, lbl_880EACF0);
    r.b35 = 0;
    r.b34 = 0;
    r.a20 = 1;
    r.a30 = self->x10;
    r.a14 = self->xb0;
    r.a18 = self->xb4;
    r.a1c = self->xb8;
    r.b36 = self->xbc;
    fn_88202488(lbl_88D41FC4->q, &r);
    ts4_str_release(r.text);
}
