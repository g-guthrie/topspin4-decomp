/* Input: pad-disconnect prompt timer (Swing_DLL.xex). While the owner's pad is connected the prompt is
 * cleared (event 0xEA954889); 2 s after a disconnect it is raised (event 0x98DD0128) through the session
 * request's event slot at +0x138 (same slot as me_flush_pending_event_88917340). */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct Q5sPromptSlot { u8 pad0; u8 armed; char pad2[2]; u32 hash; int count; } Q5sPromptSlot;
typedef struct Q5sPromptSink { char pad[0x138]; Q5sPromptSlot ev; } Q5sPromptSink;
typedef struct Q5sPromptCtx { char pad[0x3c]; Q5sPromptSink *sink; } Q5sPromptCtx;
typedef struct Q5sPromptOwner { char pad[0x354]; u8 connected; } Q5sPromptOwner;
typedef struct Q5sPadPrompt {
    char pad[0x3c];
    Q5sPromptOwner *owner;
    char pad40[0xd4 - 0x40];
    u8 waiting;
    u8 shown;
    char padd6[2];
    float deadline;
} Q5sPadPrompt;

extern Q5sPromptCtx *g_ts4_session_context;
float ts4_get_scaled_timestamp_88883BA0(void);

static void q5s_prompt_post(Q5sPromptSlot *e, u32 hash)
{
    e->hash = hash;
    e->count = 1;
    e->armed = 1;
}

/* 0x88917380 (0x110): pad-disconnect prompt timer. */
void ts4_pad_prompt_update_88917380(Q5sPadPrompt *p)
{
    if (p->owner->connected) {
        if (!p->waiting) {
            if (p->shown) {
                q5s_prompt_post(&g_ts4_session_context->sink->ev, 0xea954889);
                p->shown = 0;
            }
            p->waiting = 1;
        }
    } else if (p->waiting) {
        float now = ts4_get_scaled_timestamp_88883BA0();
        p->waiting = 0;
        p->deadline = now + 2.0f;
    } else if (!p->shown && ts4_get_scaled_timestamp_88883BA0() > p->deadline) {
        q5s_prompt_post(&g_ts4_session_context->sink->ev, 0x98dd0128);
        p->shown = 1;
    }
}
