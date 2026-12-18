#!/usr/bin/env python3
"""Compare winner, point award, display, server and serve flags with Swing."""
import argparse
import ctypes as ct
from itertools import product
from pathlib import Path
import struct
import subprocess
import tempfile

import unicorn as uc
from unicorn import ppc_const as ppc

from check_movement_miss import ROOT, setup
from decomp_survey import Image
from check_clip_ranking import Vectors
from fn_equiv import vec_decode

WIN, SCORE, PUBLISH = 0x8865C308, 0x8866A1C8, 0x88669878
POINT_RESET, GAME_RESET = 0x88674ED0, 0x88674D58
BLOCKS = [(POINT_RESET, 0x200), (GAME_RESET, 0xA4), (0x8865C3D8, 0x17C), (WIN, 0xB4), (SCORE, 0x418), (PUBLISH, 0x21C), (0x8856AC60, 0x88),
          (0x8865C648, 0x148), (0x88676AF0, 0x2BC), (0x88676DB0, 0x1FC),
          (0x88669F30, 0xE8), (0x88676960, 0x18C), (0x88676898, 0xB8),
          (0x8866A060, 0x124), (0x8865C578, 0xD0)]
ADAPTER = """
#include "rules.h"
#include "rt1_scoring.h"

void fn_8865C648(struct Rt1Scoring *);
void reset_fields(float *out, int *flags, int point, int next, int mode, int doubles, int a, int b)
{
    rules_shot_state s = {.counters = {8, 9}, .collector_74a = 1, .flag_37f = 1, .counter_378 = 8};
    int32_t values[2] = {a, b};
    for (int i = 0; i < 4; ++i)
        s.player[i/2][i%2] = (rules_shot_record){5, 6, 7};
    rules_reset_shots(&s, point, next, mode, doubles, values);
    for (int i = 0; i < 4; ++i) {
        rules_shot_record p = s.player[i/2][i%2];
        *out++ = p.timer;
        *out++ = p.point_value;
        *out++ = p.side_value;
    }
    flags[0] = s.counters[0];
    flags[1] = s.counters[1];
    flags[2] = s.flag_37d;
    flags[3] = s.flag_37f;
    flags[4] = s.collector_74a;
    flags[5] = s.counter_378;
}

void display(int *out, int a, int b, int tiebreak)
{
    struct {
        struct Rt1RulesInfo info;
        struct Rt1ScorePlayer players[2];
    } data = {0};
    struct Rt1Scoring scoring = {0};
    scoring.rules = &data.info;
    data.info.score.players_rel = (int)((char *)data.players - (char *)&data.info.score);
    data.info.score.tiebreak = tiebreak;
    data.info.score.deuce = data.info.score.first_deuce = 7;
    data.players[0].points = a;
    data.players[1].points = b;
    fn_8865C648(&scoring);
    out[0] = data.players[0].display;
    out[1] = data.players[1].display;
    out[2] = data.info.score.deuce;
    out[3] = data.info.score.first_deuce;
}

void score(int *out, unsigned reason, int hitter, int serve, int disabled,
           int second, int single, unsigned mode, int a, int b)
{
    rules_state s;
    rules_config cfg = {6, 3, false, false, false, single};
    rules_init(&s, &cfg, 0);
    s.second_serve = second;
    s.p[0].points = a;
    s.p[1].points = b;
    const int labels[] = {0, 15, 30, 40, -1};
    s.p[0].display = labels[a];
    s.p[1].display = labels[b];
    unsigned ev = rules_score_reason(&s, reason, hitter, 0, serve, disabled, mode);
    *out++ = s.winner;
    *out++ = !!(ev & RULES_EV_FAULT);
    *out++ = s.second_serve;
    *out++ = s.server;
    for (int i = 0; i < 2; ++i) {
        *out++ = s.p[i].points;
        *out++ = s.p[i].sets[0].games;
        *out++ = s.p[i].display;
    }
}

static rules_state match;
void begin(int super)
{
    rules_config cfg = {6, 3, false, false, false, false};
    cfg.final_set_super_tb = super;
    rules_init(&match, &cfg, 0);
}
float advance(int *out, int hitter)
{
    rules_score_reason(&match, 0x5E11F1A7u, hitter, 0, false, false, 0);
    *out++ = match.winner;
    *out++ = match.server;
    *out++ = match.cur_set;
    *out++ = match.match_over;
    *out++ = match.tiebreak;
    *out++ = match.deuce;
    *out++ = match.tb_serve_switches;
    *out++ = match.tb_changeovers;
    *out++ = match.ends_swapped;
    *out++ = match.serve_side;
    *out++ = match.point_target;
    *out++ = match.super_tiebreak;
    *out++ = match.games_to_win_set;
    for (int i = 0; i < 2; ++i) {
        *out++ = match.p[i].points;
        *out++ = match.p[i].display;
        *out++ = match.p[i].sets_won;
        for (int j = 0; j < 3; ++j)
            *out++ = match.p[i].sets[j].games;
    }
    return rules_progress(&match);
}
"""


def compile_drafts():
    from fn_check import compile_candidate
    from xcoff import read_coff

    targets = {'__savegprlr_27': 0x8856AC74, '__restgprlr_27': 0x8856ACC4,
               'ts4_scoring_add_game_88676960': 0x88676960,
               'ts4_scoring_reset_88674ED0': 0x88674ED0,
               'ts4_reset_shot_records_88674D58': 0x88674D58}
    draft = {}
    for addr, source, name in [
            (0x8865C3D8, 'drafts/me_8865C3D8_nearmiss.c', 'ts4_scoring_match_progress_8865C3D8'),
            (0x88676DB0, 'drafts/me_88676DB0_nearmiss.c', 'ts4_scoring_add_point_88676DB0'),
            (0x88676898, 'scoring_next_game.c', 'fn_88676898')]:
        obj = compile_candidate(ROOT/'src/xbox360'/source, ['/Oc'], 60)
        code, refs = read_coff(obj).function(name)
        if len(code) != dict(BLOCKS)[addr]:
            raise ValueError(f'Unexpected size for {name}')
        linked = bytearray(code)
        for ref in refs:
            opcode, = struct.unpack_from('>I', code, ref.offset)
            delta = targets[ref.symbol] - (addr + ref.offset)
            if ref.kind_name != 'REL24' or opcode >> 26 != 18 or opcode & 2 or delta % 4 or not -(1<<25) <= delta < 1<<25:
                raise ValueError(ref)
            struct.pack_into('>I', linked, ref.offset, (opcode & 0xFC000003) | (delta & 0x03FFFFFC))
        draft[addr] = bytes(linked)
    return draft


def check(lib, drafts):
    cpu, word = setup()
    image = Image(ROOT/'orig/54540859/Swing_DLL.dll')
    for page in {p for a, n in BLOCKS for p in range(a & ~4095, a+n, 4096)}:
        cpu.mem_map(page, 4096)
    for addr, size in BLOCKS:
        original = b''.join(struct.pack('>I', w) for w in image.words(addr, size))
        code = drafts.get(addr, original)
        if addr == 0x88676898 and code != original:
            raise AssertionError('Linked next-game code differs from Swing')
        cpu.mem_write(addr, code)

    vectors = Vectors(cpu)
    for addr in range(POINT_RESET, POINT_RESET+0x200, 4):
        insn = vec_decode(image.words(addr, 4)[0])
        if insn:
            cpu.hook_add(uc.UC_HOOK_CODE, vectors.execute, insn, addr, addr)

    obj, vtable, owner, flow, b44 = 0x10000, 0x10100, 0x11000, 0x12000, 0x13000
    rules, players, sets = b44+0x90, 0x14000, 0x15000
    mode, cfg, game, info, ball, pub, stats = 0x16000, 0x16100, 0x16200, 0x16500, 0x16600, 0x16700, 0x17000
    for a, v in [(obj, vtable), (obj+4, owner), (obj+8, rules), (obj+12, 6), (obj+16, 3),
                 (vtable+28, 0x8865C648), (vtable+32, WIN), (vtable+56, 0x88676AF0),
                 (vtable+64, 0x88676DB0), (pub+4, owner), (owner+40, mode), (owner+48, flow),
                 (owner+56, game), (owner+64, cfg), (owner+68, b44), (owner+72, info),
                 (owner+76, stats), (owner+92, ball), (ball+32, ball+64), (cfg+4, 6), (cfg+8, 3),
                 (b44+72, 1024-72), (rules+36, players-rules-36), (rules+40, 2)]:
        word(a, v)
    for i in range(2):
        word(players+24*i, sets+64*i-players-24*i)
        word(players+24*i+4, 3)

    def byte(a, v):
        cpu.mem_write(a, bytes([v]))

    def read(a):
        return struct.unpack('>i', cpu.mem_read(a, 4))[0]

    def run(addr, arg):
        stop = 0x8865CFF0
        for i, v in [(1, 0x1FF00), (3, arg), (4, info)]:
            cpu.reg_write(ppc.UC_PPC_REG_0+i, v)
        cpu.reg_write(ppc.UC_PPC_REG_LR, stop)
        cpu.emu_start(addr, stop, count=4000)
        if cpu.reg_read(ppc.UC_PPC_REG_PC) != stop:
            raise RuntimeError(hex(cpu.reg_read(ppc.UC_PPC_REG_PC)))
        return ct.c_int(cpu.reg_read(ppc.UC_PPC_REG_3)).value

    # Independent writable records for the score, per-side stats, markers
    # and four player states. Include a null controller in the player list.
    cpu.mem_map(0x20000, 0x8000)
    sides, data, records, collector = 0x20000, 0x20200, 0x20800, 0x21000
    teams, controllers, states, markers = 0x21800, 0x21A00, 0x22000, 0x27000
    for a, v in [(stats+32, sides), (stats+40, data), (stats+44, records),
                 (stats+52, owner), (stats+56, collector), (owner+120, mode+128),
                 (owner+16, teams), (owner+4, controllers), (owner+8, controllers+20),
                 (sides+180, 76), (data+92, 256-92), (records, states-records),
                 (records+4, 4), (data+60, markers-data-60), (data+64, 3)]:
        word(a, v)
    for team in range(2):
        base = teams+64+team*128
        word(teams+4*team, base)
        word(base+16, base+64)
        for member in range(2):
            i = team*2+member
            player = controllers+64+128*i
            word(controllers+4*(3-i), player)
            word(base+64+4*member, player)
            word(player+20, i)
            word(player+116, states+i*0x1070)
            cpu.mem_write(states+i*0x1070+0x8E0, struct.pack('>4f', i, 11+i, 22+i, 33+i))

    def seed_resets():
        for i in range(4):
            cpu.mem_write(states+i*0x1070+0xF80, struct.pack('>3f', 5, 6, 7))
        cpu.mem_write(stats+0x320, bytes(64))
        cpu.mem_write(stats+0x39C, struct.pack('>2I', 8, 9))
        cpu.mem_write(markers, bytes([3])*48)
        word(stats+0x378, 8)
        byte(stats+0x37D, 0)
        byte(stats+0x37F, 1)
        byte(collector+0x74A, 1)

    def verify_resets(point, game_end, kind, doubles):
        fields, flags = (ct.c_float*12)(), (ct.c_int*6)()
        lib.reset_fields(fields, flags, point, game_end, kind, doubles,
                         read(sides+268), read(sides+292))
        for i in range(4):
            expected = fields[3*i:3*i+3]
            actual = struct.unpack('>3f', cpu.mem_read(states+i*0x1070+0xF80, 12))
            position = struct.pack('>4f', i, 11+i, 22+i, 33+i) if point else bytes(16)
            if list(actual) != expected or cpu.mem_read(stats+0x320+i*16, 16) != position:
                raise AssertionError((i, actual, expected, point, game_end, kind, doubles))
        marker = bytes([3])*12 + (bytes(2) if game_end else bytes([3])*2) + bytes([3])*2
        if cpu.mem_read(markers, 48) != marker*3:
            raise AssertionError('Incorrect game marker reset')
        if struct.unpack('>2I', cpu.mem_read(stats+0x39C, 8)) != tuple(flags[:2]):
            raise AssertionError('Incorrect game counters')
        actual_flags = tuple(cpu.mem_read(a, 1)[0] for a in (stats+0x37D, stats+0x37F, collector+0x74A))
        if actual_flags != tuple(flags[2:5]) or read(stats+0x378) != flags[5]:
            raise AssertionError(('Incorrect point reset', actual_flags, list(flags)))

    resets = 0
    for kind, doubles, counts, point, game_end in product(
            [1, 2], range(2), [(2, 1), (1, 2), (-1, 0), (0, -1), (1, 1)], range(2), range(2)):
        seed_resets()
        word(mode+128, kind)
        for i in range(2):
            word(teams+64+128*i+44, 2 if doubles else 1)
            word(sides+256+24*i+12, counts[i])
        if game_end:
            run(GAME_RESET, stats)
        if point:
            run(POINT_RESET, stats)
        verify_resets(point, game_end, kind, doubles)
        resets += 1
    print(f'{resets} player and shot reset combinations matched')
    word(mode+128, 2)
    for i in range(2):
        word(teams+64+128*i+44, 2)

    displays = 0
    for a, b, tie in product([*range(11), 98, 99], [*range(11), 98, 99], range(2)):
        word(players+12, a)
        word(players+36, b)
        word(players+20, -2)
        word(players+44, -2)
        byte(rules+52, tie)
        byte(rules+54, 7)
        byte(rules+55, 7)
        run(0x8865C648, obj)
        expected = [read(players+20), read(players+44), *cpu.mem_read(rules+54, 2)]
        out = (ct.c_int*4)()
        lib.display(out, a, b, tie)
        if list(out) != expected:
            raise AssertionError((a, b, tie, list(out), expected))
        displays += 1
    word(rules+52, 0)
    print(f'{displays} display and deuce flag combinations matched')

    reasons = (0xC9238771, 0xC222A5E0, 0x79EE9B03, 0x3C1D5115, 0x5E11F1A7, 0x7DDEC718, 0xA03CA0ED)
    for reason, hitter, loser in product((*reasons, 0x22703895), range(2), range(2)):
        word(info, reason)
        word(flow+124, hitter)
        word(b44+100, loser)
        if run(WIN, obj) != lib.rules_point_winner(reason, hitter, loser):
            raise AssertionError((reason, hitter, loser))

    cases = 0
    for reason, hitter, serve, disabled, second, single, outcome, points, counts in product(
            reasons, range(2), range(2), range(2), range(2), range(2),
            (0, 0x8F903DFB, 0x02315629), [(0, 0), (2, 2), (3, 3), (4, 3), (3, 4)],
            [(0, 0), (1, 0), (0, 1), (1, 1)]):
        if not serve and (reason == 0xC9238771 or second or outcome):
            continue
        word(flow+124, hitter)
        cpu.mem_write(flow+145, bytes(5))
        byte(flow+808, disabled)
        byte(flow+810, serve)
        word(info, reason)
        word(rules+64, reason)
        byte(rules+62, 1)
        byte(rules+9, second)
        word(ball+108, outcome)
        word(b44+84, 0)
        word(b44+224, 4)
        byte(game+480, single)
        seed_resets()
        byte(stats+28, 0)
        byte(data+113, 9)
        for i, score in enumerate(points):
            word(sides+256+24*i+12, counts[i])
            word(data+256+308*i+212, 10+i)
            word(players+24*i+12, score)
            word(players+24*i+20, (0, 15, 30, 40, -1)[score])
            word(sets+64*i, 0)
        run(SCORE, obj)
        run(PUBLISH, pub)
        actual = [read(rules+72), cpu.mem_read(flow+149, 1)[0], cpu.mem_read(rules+9, 1)[0], read(b44+84)]
        for i in range(2):
            actual.extend([read(players+24*i+12), read(sets+64*i), read(players+24*i+20)])
        args = reason, hitter, serve, disabled, second, single, outcome, *points
        out = (ct.c_int*10)()
        lib.score(out, *args)
        if actual != list(out):
            raise AssertionError((args, actual, list(out)))
        winner = out[0]
        ended = bool(out[5] or out[8])
        verify_resets(winner != -1, ended, 2, True)
        held = ended and counts[1-winner] == 0
        if cpu.mem_read(stats+28, 1)[0] != ended or cpu.mem_read(data+113, 1)[0] != (held if ended else 9):
            raise AssertionError(('Game event flags', args, counts))
        for i in range(2):
            if read(data+256+308*i+212) != 10+i+int(held and winner == i):
                raise AssertionError(('Game counter', args, counts, i))
        cases += 1
    print(f'32 winner decisions and {cases} point outcomes matched')

    # Standard game, start of a tie-break, already active tie-break,
    # and short format. Nonzero set indices check the 12-byte stride.
    for cur, a, b, tie, short in product(range(3), [5, 6, 7], [5, 6, 7], range(2), range(2)):
        word(rules+48, cur)
        word(sets+cur*12, a)
        word(sets+64+cur*12, b)
        word(cfg+120, 0x4035E2DF if short else 0)
        byte(rules+52, tie)
        word(b44+224, 10)
        run(0x88676898, obj)
        expected_tie = a == b == 6
        target = (10 if tie else 7) if expected_tie else (1 if short else 4)
        if cpu.mem_read(rules+52, 1)[0] != expected_tie or read(b44+224) != target:
            raise AssertionError((cur, a, b, tie, short))
    word(cfg+120, 0)
    print('108 next-game target cases matched')

    for i in range(2):
        word(sides+256+24*i+12, 0)
    games = '00001111'
    split = '0000'*6 + '1111'*6
    sequences = ['0000'*12, '1111'*12, split + '0000'*6,
                 (games*6 + '01010101010100')*2, split + games*6 + '10'*8 + '11',
                 games*6 + '01'*98 + '0' + '0000'*6]
    matches = [(seq, False) for seq in sequences]
    matches += [(split + finish, True) for finish in ['0'*10, '1'*10, '01'*10+'11']]
    lib.advance.restype = ct.c_float
    total = 0
    for seq, super_tb in matches:
        lib.begin(super_tb)
        byte(obj+21, super_tb)
        word(obj+12, 6)
        cpu.mem_write(flow+145, bytes(5))
        byte(flow+808, 0)
        byte(flow+810, 0)
        byte(obj+32, 0)
        word(obj+24, 0)
        word(obj+28, 0)
        word(b44+84, 0)
        word(b44+1028, 0x317C51B7)
        word(b44+224, 4)
        word(rules+48, 0)
        word(rules+52, 0)
        word(info, 0x5E11F1A7)
        word(rules+64, 0x5E11F1A7)
        byte(rules+9, 0)
        word(ball+108, 0)
        byte(game+480, 0)
        for i in range(2):
            cpu.mem_write(players+24*i+12, bytes(12))
            cpu.mem_write(sets+64*i, bytes(36))
        for index, hitter in enumerate(seq):
            word(flow+124, int(hitter))
            byte(rules+62, 1)
            seed_resets()
            run(SCORE, obj)
            ended = bool(cpu.mem_read(flow+145, 1)[0])
            verify_resets(True, ended and not cpu.mem_read(obj+32, 1)[0], 2, True)
            run(PUBLISH, pub)
            actual = [read(rules+72), read(b44+84), read(rules+48), cpu.mem_read(obj+32, 1)[0],
                      cpu.mem_read(rules+52, 1)[0], cpu.mem_read(rules+54, 1)[0],
                      read(obj+28), read(obj+24), int(read(b44+1028) != 0x317C51B7),
                      int((read(b44+88) & 0xFFFFFFFF) == 0xD826E563),
                      read(b44+224), cpu.mem_read(rules+53, 1)[0], read(obj+12)]
            for i in range(2):
                rec = players+24*i
                actual.extend([read(rec+12), read(rec+20), read(rec+16)])
                actual.extend(read(sets+64*i+j*12) for j in range(3))
            out = (ct.c_int*25)()
            progress = lib.advance(out, int(hitter))
            if cpu.mem_read(flow+0x32C, 4) != struct.pack('>f', progress):
                raise AssertionError((index, progress, struct.unpack('>f', cpu.mem_read(flow+0x32C, 4))))
            if bool(actual[3]) != (index == len(seq)-1):
                raise AssertionError(('Unexpected match end', index, len(seq)))
            if actual != list(out):
                raise AssertionError((index, seq[:index+1], actual, list(out)))
            total += 1
        if not actual[3]:
            raise AssertionError('Incomplete match')
    print(f'{total} successive point states matched across {len(matches)} matches')


if __name__ == '__main__':
    parser = argparse.ArgumentParser()
    parser.add_argument('--drafts', action='store_true', help='Also run the Xbox-compiled scoring drafts')
    args = parser.parse_args()
    with tempfile.TemporaryDirectory() as tmp:
        path = Path(tmp)/'score.so'
        ref = ROOT/'ref/gameplay'
        subprocess.run(['cc', '-std=c11', '-O2', '-shared', '-fPIC', '-I', str(ref),
                        '-I', str(ROOT/'src/xbox360'), str(ROOT/'src/xbox360/scoring_display.c'),
                        str(ref/'rules.c'), '-x', 'c', '-', '-o', str(path)],
                       input=ADAPTER, text=True, check=True)
        model = ct.CDLL(str(path))
        check(model, {})
        if args.drafts:
            print('Xbox point-award and progress drafts with exact next-game routine:')
            check(model, compile_drafts())
