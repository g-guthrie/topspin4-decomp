/* nearmiss: 52 off (register cascade from the header); concrete blocker: the target loads dict->nwords twice (lwz r10 / lwz r7 from 0(r11)) and keeps a dead copy mr r9,r11 of the dict pointer; every C form tried (inline accessors, hoisted or in-loop, two dict reads) CSEs the two loads, which shifts every register in the loop. Loop body and call order already line up. */
/* Swing_DLL.xex 0x881C3960: expands a dictionary-compressed string. src[0] is the token count;
   tokens below 0x80 are literal bytes, otherwise (lo & 0x7F) | next << 7 indexes the word offset
   table of the dictionary (self->owner->dict) whose entries are length-prefixed byte runs.
   The expanded text is NUL terminated in a 4 KB stack buffer and assigned to out. */
typedef unsigned int u32;
typedef unsigned char u8;

typedef struct EngDict {
    u32 nwords;
    u32 runs_off;
    u32 tab[1];
} EngDict;

typedef struct EngDictOwner {
    EngDict *dict;
} EngDictOwner;

static __inline u32 *eng_dict_words(EngDict *d)
{
    return &d->tab[d->nwords + 1];
}

static __inline u8 *eng_dict_runs(EngDict *d)
{
    return (u8 *)&d->tab[d->tab[d->nwords] + d->nwords + 1] + d->runs_off;
}

typedef struct EngDictText {
    EngDictOwner *owner;
} EngDictText;

char *ts4_copy_bytes(char *dst, const char *src, unsigned int n);
extern void ts4_loop_call_seq_u8_off0_8819B148(void *dst, const char *s);

void ts4_dict_text_decode_881C3960(EngDictText *self, void *out, const u8 *src)
{
    EngDict *d = self->owner->dict;
    u8 *runs = eng_dict_runs(d);
    u32 *words = eng_dict_words(self->owner->dict);
    char buf[0x1000];
    char *o = buf;
    u32 n = *src++;
    u32 i;
    for (i = 0; i < n; i++) {
        u32 c = *src++;
        if (c < 0x80) {
            *o++ = (char)c;
        } else {
            u8 *run = runs + words[(c & 0x7F) + (*src++ << 7)];
            u32 len = run[0];
            i++;
            ts4_copy_bytes(o, (const char *)run + 1, len);
            o += len;
        }
    }
    *o = 0;
    ts4_loop_call_seq_u8_off0_8819B148(out, buf);
}
