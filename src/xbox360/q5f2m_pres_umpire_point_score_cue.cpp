/*
 * Swing_DLL.xex 0x8888CCE8 (pres): umpire in-game point-score cue.  Outside tie-breaks and the
 * four mode_1d0 modes / King of the Court: "Root/Umpire/Rally<word>/<a>-<b>" (order chosen by the
 * rally serve-order flag), ".../Deuce" (equal points from the fourth point on) or
 * ".../Advantage|<name cue>" when one side's point value is -1.  Otherwise, with both point
 * counts at most 30, the tie-break forms "<n>All" or "BeginWith/<hi>|EndWith/<lo>|<leader cue>".
 * Route: plain, no extra flags (as gp5_umpire_announce.cpp), C++.
 * Codegen notes: the self-relative table pointer needs a named `rel` local that is reused for
 * the Deuce test (with the inline accessor the rel/label/word registers rotate, 26 off); the
 * match pointer is read inside the condition, not before it; "Normal" is copied with byte loops.
 */
#include "gp5_types.h"

extern "C" void *memset(void *dst, int value, gp5_u32 size);
#pragma intrinsic(memset)

extern "C" {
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

extern "C" Gp5Str256 ts4_umpire_point_score_cue_8888CCE8(const Gp5SoundEvents *ev)
{
    struct {
        char reserved[0x30];
        char word[16];
        char text[0x140];
    } sc;
    struct {
        Gp5StrRaw team0_leads_name;
        Gp5StrRaw team1_leads_name;
        Gp5StrRaw advantage_name;
    } names;
    const Gp5RallyState *rally;
    const Gp5ScoreBlock *score;
    const Gp5MatchContext *match;
    const char *tables;
    int points_team0;
    int points_team1;
    int i;
    const int *rel;

    sc.text[0] = 0;
    memset(&sc.text[1], 0, 0x13f);
    rally = ev->rally;
    score = &rally->score;
    rel = &score->tables_offset;
    tables = (const char *)rel + *rel;
    points_team0 = *(const int *)(tables + 0x14);
    points_team1 = *(const int *)(tables + 0x2c);
    for (i = 0; i < 7; i++) sc.word[i] = lbl_880DEA28[i];
    for (i = 7; i < 16; i++) sc.word[i] = 0;
    if (score->is_tiebreak != 1
        && (match = ev->match, match->mode_1d0 != 0xD8898BEC) && match->mode_1d0 != 0xDC5643EE
        && match->mode_1d0 != 0x5EC3EE35 && match->mode_1d0 != 0xDA442B95
        && match->game_mode_hash != GP5_HASH_KING_OF_THE_COURT) {
        if (points_team0 == -1 || points_team1 == -1) {
            ts4_umpire_player_name_cue_8888C620(names.advantage_name.str(), ev, points_team0 != -1, 0);
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEAE4, sc.word, names.advantage_name.str()->c_str());
        } else if (points_team0 == points_team1 && *(const int *)((const char *)rel + *rel + 0xc) >= 4) {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEAC8, sc.word);
        } else if (rally->serve_order_flag == 0) {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEAAC, sc.word, points_team0, points_team1);
        } else {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEAAC, sc.word, points_team1, points_team0);
        }
    } else if (points_team0 <= 30 && points_team1 <= 30) {
        if (points_team0 == points_team1) {
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEA30, points_team0);
        } else if (points_team0 > points_team1) {
            ts4_umpire_player_name_cue_8888C620(names.team0_leads_name.str(), ev, 0, 0);
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEA58, points_team0, points_team1,
                names.team0_leads_name.str()->c_str());
        } else {
            ts4_umpire_player_name_cue_8888C620(names.team1_leads_name.str(), ev, 1, 0);
            ts4_format_text(sc.text, sizeof(sc.text), lbl_880DEA58, points_team1, points_team0,
                names.team1_leads_name.str()->c_str());
        }
    }
    return Gp5Str256(sc.text);

}
