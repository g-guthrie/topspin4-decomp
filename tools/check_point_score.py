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

WIN, SCORE, PUBLISH = 0x8865C308, 0x8866A1C8, 0x88669878
BLOCKS = [(0x8865C3D8, 0x17C), (WIN, 0xB4), (SCORE, 0x418), (PUBLISH, 0x21C), (0x8856AC60, 0x88),
          (0x8865C648, 0x148), (0x88676AF0, 0x2BC), (0x88676DB0, 0x1FC),
          (0x88669F30, 0xE8), (0x88676960, 0x18C), (0x88676898, 0xB8),
          (0x8866A060, 0x124), (0x8865C578, 0xD0)]
ADAPTER = """
#include "rules.h"
#include "rt1_scoring.h"

void fn_8865C648(struct Rt1Scoring *);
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
    for page in {a & ~4095 for a, _ in BLOCKS} | {0x88674000}:
        cpu.mem_map(page, 4096)
    for addr, size in BLOCKS:
        original = b''.join(struct.pack('>I', w) for w in image.words(addr, size))
        code = drafts.get(addr, original)
        if addr == 0x88676898 and code != original:
            raise AssertionError('Linked next-game code differs from Swing')
        cpu.mem_write(addr, code)

    def skip(cpu, addr, size, _):
        cpu.reg_write(ppc.UC_PPC_REG_PC, cpu.reg_read(ppc.UC_PPC_REG_LR))

    # Unrelated per-shot record resets.
    for addr in (0x88674ED0, 0x88674D58):
        cpu.hook_add(uc.UC_HOOK_CODE, skip, None, addr, addr)
    obj, vtable, owner, flow, b44 = 0x10000, 0x10100, 0x11000, 0x12000, 0x13000
    rules, players, sets = b44+0x90, 0x14000, 0x15000
    mode, cfg, game, info, ball, pub, stats = 0x16000, 0x16100, 0x16200, 0x16500, 0x16600, 0x16700, 0x17000
    for a, v in [(obj, vtable), (obj+4, owner), (obj+8, rules), (obj+12, 6), (obj+16, 3),
                 (vtable+28, 0x8865C648), (vtable+32, WIN), (vtable+56, 0x88676AF0),
                 (vtable+64, 0x88676DB0), (pub+4, owner), (owner+40, mode), (owner+48, flow),
                 (owner+56, game), (owner+64, cfg), (owner+68, b44), (owner+72, info),
                 (owner+76, stats), (owner+92, ball), (ball+32, ball+64), (cfg+4, 6), (cfg+8, 3),
                 (stats+32, b44-36), (stats+40, stats+256), (stats+348, 512),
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
    for reason, hitter, serve, disabled, second, single, outcome, points in product(
            reasons, range(2), range(2), range(2), range(2), range(2),
            (0, 0x8F903DFB, 0x02315629), [(0, 0), (2, 2), (3, 3), (4, 3), (3, 4)]):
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
        for i, score in enumerate(points):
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
            run(SCORE, obj)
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
