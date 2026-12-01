/* Q5S r7 shot: player stat-ratio curve refresh (Swing_DLL.xex 0x8869D720, LTCG MATCH). */
#include "include/ts4/ts4.h"
struct Ga3Obj74;
int ga3_has_entry_above_half_8868F0D8(struct Ga3Obj74 *self, unsigned *key);
typedef struct Q5sR7Stat { int count; float value; } Q5sR7Stat;
static __inline void q5s_r7_stat_update(Ts4Player *p, Q5sR7Stat *s, char *curve)
{
    s->value = ts4_range_lookup_881899D8((float)s->count / (float)**(int **)((char *)p->match + 0x44), curve);
}
void ts4_player_update_stat_curves_8869D720(Ts4Player *self)
{
    char *d = *(char **)((char *)self->world + 0x6c);
    unsigned key;
    if (*(unsigned char *)(*(char **)((char *)self + 0x88) + 0xa4) == 0) {
        key = 0x82E4BF1A;
        if ((unsigned char)ga3_has_entry_above_half_8868F0D8((struct Ga3Obj74 *)self, &key)) {
            q5s_r7_stat_update(self, (Q5sR7Stat *)((char *)self->state + 0xdfc), d + 0x914);
            q5s_r7_stat_update(self, (Q5sR7Stat *)((char *)self->state + 0xe04), d + 0x920);
        } else {
            q5s_r7_stat_update(self, (Q5sR7Stat *)((char *)self->state + 0xdfc), d + 0x8fc);
            q5s_r7_stat_update(self, (Q5sR7Stat *)((char *)self->state + 0xe04), d + 0x908);
        }
    }
}
