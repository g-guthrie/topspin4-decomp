/* 0x888C28A0: build the replay debug overlay text (result unused in the shipped build): the mode
 * name by the config's mode hash, the crop range line and the help line, then the status line for
 * the recording / crop-editing / editing state. Plain route. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sWorldReplayDbg_Cfg {
    char pad_000[0x9e8];
    int crop_frame;     /* +0x9E8 */
    int record_frame;   /* +0x9EC */
    int replay_frame;   /* +0x9F0 */
    char pad_9f4[8];
    u32 mode;           /* +0x9FC */
    char pad_a00[4];
    int max_frame;      /* +0xA04 */
} Q5sWorldReplayDbg_Cfg;
typedef struct Q5sWorldReplayDbg_Self {
    char pad_00[0x1c];
    Q5sWorldReplayDbg_Cfg *cfg; /* +0x1C */
    char pad_20[0x10];
    u32 state;          /* +0x30 */
    char pad_34[0x12];
    u8 crop_mode;       /* +0x46 */
    char pad_47[9];
    int crop_start;     /* +0x50 */
    int crop_end;       /* +0x54 */
} Q5sWorldReplayDbg_Self;

extern const char lbl_880D763C[];   /* "Recording" */
extern const char lbl_880D7644[];   /* "Pause" */
extern const char lbl_880D7650[];   /* "Replaying" */
extern const char lbl_880D765C[];   /* "None" */
extern const char lbl_880D8EC8[];
extern const char lbl_880D8F1C[];
extern const char lbl_880D8F58[];
extern const char lbl_880D8FA8[];
extern const char lbl_880D9000[];
extern int ts4_format_text(char *out, u32 size, const char *fmt, ...);

void ts4_world_replay_debug_text_888C28A0(Q5sWorldReplayDbg_Self *self)
{
    struct { char head[0x40]; char mode[0x80]; } m;    /* the first 0x40 bytes are never touched */
    char line[0x80];
    char range[0x80];
    switch (self->cfg->mode) {
    case 0x165BBDE9:
        ts4_format_text(m.mode, 0x80, lbl_880D763C);
        break;
    case 0x39A2A9F0:
        ts4_format_text(m.mode, 0x80, lbl_880D7650);
        break;
    case 0x6C333F1D:
        ts4_format_text(m.mode, 0x80, lbl_880D7644);
        break;
    case 0xDFA2AFF1:
        ts4_format_text(m.mode, 0x80, lbl_880D765C);
        break;
    }
    if (self->state == 0x9C989AA7) {
        ts4_format_text(line, 0x80, lbl_880D8EC8, m.mode, self->cfg->record_frame, self->cfg->max_frame);
    } else {
        if (self->crop_start != -1 && self->crop_end != -1)
            ts4_format_text(range, 0x80, lbl_880D8F1C, self->crop_start, self->crop_end - 1,
                            self->crop_end - self->crop_start, self->cfg->crop_frame);
        ts4_format_text(range, 0x80, lbl_880D8F58);
        if (self->crop_mode)
            ts4_format_text(line, 0x80, lbl_880D8FA8, m.mode, self->cfg->replay_frame - self->crop_start,
                            self->crop_end - self->crop_start);
        else
            ts4_format_text(line, 0x80, lbl_880D9000, m.mode, self->cfg->replay_frame, self->cfg->max_frame);
    }
}
