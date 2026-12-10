/* NEAR MISS 0x8888CB48: 1 off (perm_auto best; supersedes the 6-off q5f2d draft). Remaining: target add r7,r10,r7 vs ours add r7,r7,r10. Contexts: gp5_umpire_announce.cpp, q5s_eng_format_text.c, flags(/Ob1):hs1_strbuf.c, pp1_pool_primer.c; LTCG /Oc. */
/* nearmiss: 6 off (no perm run); 0x8888CB48 umpire game-score cue text. Only the g0/g1 table-index address math at +0x54..+0x78 differs: target is add r11,r11,r9 (rel + *rel); addi r9,r11,0x18; lwz r7,0x18(r11); add r7,r10,r7; lwz r8,0(r11); add r10,r8,r10; lwzx r28,r7,r9; lwzx r29,r10,r11. 24 operand-order variants of tables/g0/g1 all stay at 6 off. Supersedes the 58-off gp5_umpire_score_nearmiss.cpp approach. */
typedef unsigned int u32;
typedef unsigned char u8;
#ifdef _MSC_VER
extern void *memset(void *, int, unsigned int);
#pragma function(memset)
#else
#include <string.h>
#endif
typedef struct Name { const char *p; char buf[0x10c]; } Name;
typedef struct Str256 { char b[0x100]; } Str256;
typedef struct Score {
    char pad0[0x24]; int tables_offset; char pad28[8]; int set_index; u8 is_tiebreak; char pad35[0x13];
    int team_cue; char pad4c[4]; int tiebreak_points; char pad54[0x1c]; int plural_flag;
} Score;
typedef struct Rally { char pad0[0x90]; Score score; } Rally;
typedef struct Events { char pad0[0x30]; Rally *rally; } Events;
extern const char lbl_880DEB08[], lbl_880DEB70[], lbl_880DEBD8[], lbl_880DEC20[], lbl_880DEC70[];
extern void ts4_umpire_player_name_cue_8888C620(Name *result, const Events *ev, int team, u8 begin_with);
extern int ts4_format_text(char *dst, u32 size, const char *fmt, ...);
extern void ts4_small_string256_from_cstr_881A5020(Str256 *out, const char *s);

Str256 *f(Str256 *out, const Events *ev)
{ const Events* ev_73 = ev; 
    char text[256] = { 0 };
    Name n0, n1, n2;
    const Score *score;
    const int *rel;
    const char *tables;
    int g0, g1;
    score = &ev_73->rally->score;
    rel = &score->tables_offset;
    { const char* t341; t341 = (const char *)rel; tables = t341 + (*rel); }
    {
        const int *t0 = (const int *)tables;
        const int *t1 = (const int *)(tables + 0x18);
        int stride = score->set_index * 12;
        g0 = *(const int *)((const char *)t0 + (*t0 + stride));
        g1 = *(const int *)((const char *)t1 + (*t1 + stride));
    }
    ts4_umpire_player_name_cue_8888C620(&n0, ev_73, score->team_cue, 0);
    if (score->is_tiebreak) {
        if (score->tiebreak_points == 7)
            ts4_format_text(text, sizeof(text), lbl_880DEB08, n0.p, g0);
        else
            ts4_format_text(text, sizeof(text), lbl_880DEB70, n0.p, g0);
    } else if (g0 == g1) {
        ts4_format_text(text, sizeof(text), lbl_880DEBD8, n0.p, g0);
    } else if (g0 > g1) {
        ts4_umpire_player_name_cue_8888C620(&n1, ev_73, 0, 1);
        if (ev_73->rally->score.plural_flag == 1)
            ts4_format_text(text, sizeof(text), lbl_880DEC20, n0.p, n1.p, g0, g1);
        else
            ts4_format_text(text, sizeof(text), lbl_880DEC70, n0.p, n1.p, g0, g1);
    } else {
        ts4_umpire_player_name_cue_8888C620(&n2, ev_73, 1, 1);
        if (ev->rally->score.plural_flag == 1)
            ts4_format_text(text, sizeof(text), lbl_880DEC20, n0.p, n2.p, g1, g0);
        else
            ts4_format_text(text, sizeof(text), lbl_880DEC70, n0.p, n2.p, g1, g0);
    }
    ts4_small_string256_from_cstr_881A5020(out, text);
    return out;
}
