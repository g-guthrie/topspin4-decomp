/*
 * Top Spin 4 (Swing_DLL.xex): animation debug text (q5s round 7, subsystem anim).
 * Plain route (tools/fn_check.py, base flags).
 */
extern int ts4_format_text(char *dst, unsigned size, const char *fmt, ...);
extern char lbl_88C6C3E8[];
extern const char lbl_880F5FA4[]; /* "Play %d at @%.2f Weight %.2f" */
extern const char lbl_880E1564[]; /* "Null" */

typedef struct Ts4AnimDebugClip {
    char pad_0000[0x2];
    short id;                                    /* +0x02 */
} Ts4AnimDebugClip;

/* One queued animation command (0x1C bytes). */
typedef struct Ts4AnimDebugCmd {
    unsigned int kind;                           /* +0x00 0 = none, 1 = play */
    Ts4AnimDebugClip *clip;                      /* +0x04 */
    char pad_0008[0x4];
    float at;                                    /* +0x0C */
    char pad_0010[0x4];
    float weight;                                /* +0x14 */
    char pad_0018[0x4];
} Ts4AnimDebugCmd;

typedef struct Ts4AnimDebugCmdList {
    Ts4AnimDebugCmd *begin;                      /* +0x00 */
    Ts4AnimDebugCmd *end;                        /* +0x04 */
} Ts4AnimDebugCmdList;

typedef struct Ts4AnimDebugSink {
    int out;                                     /* +0x00 defaults to lbl_88C6C3E8 (cmpwi null test) */
} Ts4AnimDebugSink;

/* Stack text line: 0x30 bytes ahead of the 0x80-byte text (frame 0x130, text at r1+0x80; the head is never
 * touched in this function). */
typedef struct Ts4AnimDebugLine {
    char head[0x30];                             /* +0x00 */
    char text[0x80];                             /* +0x30 */
} Ts4AnimDebugLine;

/* 0x88644990: format every queued command ("Null" or "Play %d at @%.2f Weight %.2f") into a local buffer. */
void ts4_anim_debug_format_commands_88644990(Ts4AnimDebugSink *sink, Ts4AnimDebugCmdList *list)
{
    Ts4AnimDebugLine line;
    Ts4AnimDebugCmd *it;
    Ts4AnimDebugCmd *end;
    if (sink->out == 0)
        sink->out = (int)(long)lbl_88C6C3E8;
    end = list->end;
    for (it = list->begin; it != end; it++) {
        switch (it->kind) {
        case 0:
            ts4_format_text(line.text, 0x80, lbl_880E1564);
            break;
        case 1:
            ts4_format_text(line.text, 0x80, lbl_880F5FA4, it->clip->id, it->at, it->weight);
            break;
        }
    }
}
