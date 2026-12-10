/* nearmiss: 1 off (perm best 1); operand order of one add
 * Swing_DLL.xex 0x8888CB48 (pres, 0x1a0): umpire game-score cue (sibling of the matched
 * 0x8888CCE8 in q5f2m_pres_umpire_point_score_cue.cpp).  Plain route, no flags, C++.
 * Only diff, at 0x8888CBB0: target `add r7,r10,r7` (stride + *table1), candidate `add r7,r7,r10`.
 * Closed since gp5_umpire_score_nearmiss.cpp (49 off with today's checker):
 *  - the Leads/Lead wording is two full ts4_format_text calls under `if (plural_flag == 1)`; the
 *    compiler hoists the argument setup and tail-merges (a format local or ?: gives 39-49 off);
 *  - reading set_index before taking `rel` flips the first add to `add r11,r11,r9`.
 * Tried on the last add without effect: both source operand orders, table/stride declaration
 * orders, block-scoped table1, offset locals, unsigned stride, typed team/set structs, an inline
 * accessor, 0-9 dead-local pads at function and block scope, perm_auto 240 s.
 */
#include "../gp5_types.h"

extern "C" void *memset(void *dst, int value, gp5_u32 size);
#pragma intrinsic(memset)

extern "C" {
extern char lbl_880DEB08[]; /* "Root/Umpire/GameNormal/Game|%s||Root/Umpire/GameNormal/%iGameAll||Root/Umpire/GameNormal/TieBreak" */
extern char lbl_880DEB70[]; /* same, ending in "SuperTieBreak" */
extern char lbl_880DEBD8[]; /* "Root/Umpire/GameNormal/Game|%s||Root/Umpire/GameNormal/%iGameAll" */
extern char lbl_880DEC20[]; /* "Root/Umpire/GameNormal/Game|%s||%s|Root/Umpire/GameNormal/Leads%iGameTo%i" */
extern char lbl_880DEC70[]; /* "Root/Umpire/GameNormal/Game|%s||%s|Root/Umpire/GameNormal/Lead%iGameTo%i" */
extern char lbl_880DEA28[]; /* "Normal" */
extern char lbl_880DEA30[]; /* "Root/Umpire/TieBreakNormal/%iAll" */
extern char lbl_880DEA58[]; /* "Root/Umpire/TieBreakNormal/BeginWith/%i|Root/Umpire/TieBreakNormal/EndWith/%i|%s" */
extern char lbl_880DEAAC[]; /* "Root/Umpire/Rally%s/%i-%i" */
extern char lbl_880DEAC8[]; /* "Root/Umpire/Rally%s/Deuce" */
extern char lbl_880DEAE4[]; /* "Root/Umpire/Rally%s/Advantage|%s" */
}

/* Score tables hang off the score block through a self-relative offset (+0x24). */
static __forceinline const char *gp5_score_tables(const Gp5ScoreBlock *score)
{
    const int *rel = &score->tables_offset;
    return (const char *)rel + *rel;
}

/* fn_8888C620 viewed through its hidden return-slot pointer (r3). */
extern "C" void ts4_umpire_player_name_cue_8888C620(
    Gp5Str256 *result, const Gp5SoundEvents *ev, int team, gp5_u8 begin_with);

/*
 * Swing_DLL.xex 0x8888CB48: umpire game-score cue for the current set:
 * "Game <name>", "<n> GameAll", or "<name> leads <a> games to <b>".
 * NOT matched: 1 instruction off (see the header).
 */
extern "C" Gp5Str256 ts4_umpire_game_score_cue_8888CB48(const Gp5SoundEvents *ev)
{
    Gp5Scratch<0x40, 256> sc;
    struct {
        Gp5StrRaw leader_name;
        Gp5StrRaw trailer_name_a;
        Gp5StrRaw trailer_name_b;
    } names;
    const Gp5ScoreBlock *score;
    const int *rel;
    const char *tables;
    int set_index;
    int games_team0;
    int games_team1;

    sc.text[0] = 0;
    memset(&sc.text[1], 0, 255);
    score = &ev->rally->score;
    set_index = score->set_index;
    rel = &score->tables_offset;
    tables = (const char *)rel + *rel;
    {
        const int *table0 = (const int *)tables;
        const int *table1 = (const int *)(tables + 0x18);
        int stride = set_index * 12;
        games_team0 = *(const int *)((const char *)table0 + (*table0 + stride));
        games_team1 = *(const int *)((const char *)table1 + (stride + *table1));
    }
    ts4_umpire_player_name_cue_8888C620(names.leader_name.str(), ev, score->team_cue, 0);
    if (score->is_tiebreak) {
        if (score->tiebreak_points == 7) {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEB08, names.leader_name.str()->c_str(), games_team0);
        } else {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEB70, names.leader_name.str()->c_str(), games_team0);
        }
    } else if (games_team0 == games_team1) {
        ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEBD8, names.leader_name.str()->c_str(), games_team0);
    } else if (games_team0 > games_team1) {
        ts4_umpire_player_name_cue_8888C620(names.trailer_name_a.str(), ev, 0, 1);
        if (ev->rally->plural_flag == 1) {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEC20,
                names.leader_name.str()->c_str(), names.trailer_name_a.str()->c_str(), games_team0, games_team1);
        } else {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEC70,
                names.leader_name.str()->c_str(), names.trailer_name_a.str()->c_str(), games_team0, games_team1);
        }
    } else {
        ts4_umpire_player_name_cue_8888C620(names.trailer_name_b.str(), ev, 1, 1);
        if (ev->rally->plural_flag == 1) {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEC20,
                names.leader_name.str()->c_str(), names.trailer_name_b.str()->c_str(), games_team1, games_team0);
        } else {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEC70,
                names.leader_name.str()->c_str(), names.trailer_name_b.str()->c_str(), games_team1, games_team0);
        }
    }
    return Gp5Str256(sc.text);
}

