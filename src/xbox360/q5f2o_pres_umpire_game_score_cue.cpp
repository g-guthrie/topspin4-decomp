/*
 * Swing_DLL.xex 0x8888CB48 (pres, 0x1a0): umpire game-score cue for the current set (sibling of the
 * matched 0x8888CCE8 in q5f2m_pres_umpire_point_score_cue.cpp).  Plain route, no flags, C++.
 * Codegen notes:
 *  - the per-team games tables are self-relative arrays read through an inline operator[]; that gives
 *    the `stride + offset` add for team 1, and the count of referenced locals (the typed `team_sets`
 *    alias of `tables`) gives `offset + stride` for team 0 (OP1 symbol numbering, period 8);
 *  - the Leads/Lead wording is two full ts4_format_text calls under `if (plural_flag == 1)`.
 */
#include "gp5_types.h"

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

/* ts4_umpire_player_name_cue_8888C620 viewed through its hidden return-slot pointer (r3). */
extern "C" void ts4_umpire_player_name_cue_8888C620(
    Gp5Str256 *result, const Gp5SoundEvents *ev, int team, gp5_u8 begin_with);

/* One set's entry of a team's games table (12 bytes). */
struct Gp5SetGames {
    int games;
    int unk4;
    int unk8;
};

/* Self-relative array header, 0x18 bytes; the score tables hold one per team. */
template <class T> struct Gp5RelTable {
    int offset;
    int unk4[5];
    const T &operator[](int i) const { return *(const T *)((const char *)this + offset + i * sizeof(T)); }
};

/*
 * Swing_DLL.xex 0x8888CB48: umpire game-score cue for the current set:
 * "Game <name>", "<n> GameAll", or "<name> leads <a> games to <b>".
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
    const Gp5RelTable<Gp5SetGames> *team_sets_base;
    const Gp5RelTable<Gp5SetGames> *team_sets;
    int set_index;
    int games_team0;
    int games_team1;

    sc.text[0] = 0;
    memset(&sc.text[1], 0, 255);
    score = &ev->rally->score;
    set_index = score->set_index;
    rel = &score->tables_offset;
    tables = (const char *)rel + *rel;
    team_sets_base = (const Gp5RelTable<Gp5SetGames> *)tables;
    team_sets = team_sets_base;
    games_team0 = team_sets[0][set_index].games;
    games_team1 = team_sets[1][set_index].games;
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

