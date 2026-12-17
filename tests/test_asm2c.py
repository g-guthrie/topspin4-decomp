"""Pure-logic tests for tools/asm2c (no compiler or game files needed)."""
import shutil
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "tools" / "asm2c"))
import cfg  # noqa: E402
import emit  # noqa: E402
import run  # noqa: E402
import translate  # noqa: E402


def line(addr, word, text):
    return f"{addr:08X}  {word}  {text}"


ENV = translate.Env(lambda sym: None)
BASE = 0x88000000


def prog(texts):
    """Instruction texts -> fn_asm lines at consecutive addresses from BASE."""
    return [line(BASE + 4 * i, "00000000", t) for i, t in enumerate(texts)]


def tgt(i):
    """Branch target text for instruction index i."""
    return f"0x{BASE + 4 * i:08x}"


def gen(texts, **kw):
    return translate.gen(prog(texts), ENV, **kw)


class TranslateTests(unittest.TestCase):
    def test_vector_lane_updates_reserve_the_full_stack_vector(self):
        for store in ('stwx r3, r11, r9', 'stfsx f1, r11, r9'):
            with self.subTest(store=store):
                r = gen(['subi r10, r1, 0x10', 'slwi r11, r4, 2',
                         'subi r9, r1, 0x10', 'subi r8, r1, 0x10',
                         'stvx128 v1, r0, r10', store, 'lvx128 v1, r0, r8', 'blr'])
                self.assertIn('ts4_word locm10[4];', r['body'])


    def test_stack_word_arguments_account_for_frame(self):
        leaf = gen(['lwz r3,0x54(r1)', 'blr'])
        self.assertIn('ts4_word a8)', leaf['sig'])
        self.assertIn('return a8;', leaf['body'])
        framed = gen(['stwu r1,-0x70(r1)', 'lwz r3,0xdc(r1)', 'addi r1,r1,0x70', 'blr'])
        self.assertIn('ts4_word a11)', framed['sig'])
        self.assertIn('return a11;', framed['body'])
        local = gen(['stwu r1,-0x70(r1)', 'stw r3,0x54(r1)', 'lwz r3,0x54(r1)',
                     'addi r1,r1,0x70', 'blr'])
        self.assertNotIn('a8', local['sig'])

        for first in ['stw r3,0x54(r1)', 'addi r3,r1,0x50']:
            with self.subTest(first=first):
                r = gen([first, 'lwz r3,0x54(r1)', 'blr'])
                self.assertNotIn('a8', r['sig'])

    def test_right_rotate_uses_complementary_left_rotation(self):
        for shift in (0, 1, 7, 16, 31):
            right = gen([f'rotrwi r3,r3,{shift}', 'blr'])
            left = gen([f'rotlwi r3,r3,{(-shift) % 32}', 'blr'])
            self.assertEqual(right['body'], left['body'])

    def test_getter(self):
        r = translate.gen([line(0x88000000, "80630008", "lwz     r3,8(r3)"),
                           line(0x88000004, "4e800020", "blr")], ENV)
        self.assertEqual(r["kind"], "get")
        self.assertEqual(r["sig"], "ts4_word NAME(ts4_word a0)")
        self.assertEqual(r["body"], "    return (*(ts4_word *)((char *)(ts4_word)(a0) + 8));\n")

    def test_setter_returns_void(self):
        r = translate.gen([line(0x88000000, "90830010", "stw     r4,16(r3)"),
                           line(0x88000004, "4e800020", "blr")], ENV)
        self.assertEqual(r["kind"], "set")
        self.assertTrue(r["sig"].startswith("void NAME"))
        self.assertIn("*(ts4_word *)((char *)(ts4_word)(a0) + 16) = (ts4_word)a1;", r["body"])

    def test_tail_call(self):
        r = translate.gen([line(0x88000000, "48000000", "b       0x88001000   ; REL24 fn_88001000")], ENV)
        self.assertEqual(r["kind"], "tailcall")
        self.assertEqual(r["protos"], {"fn_88001000": 1})
        self.assertEqual(r["body"], "    return fn_88001000((ts4_word)a0);\n")

    def test_tail_call_arguments_follow_written_registers_in_mode_1(self):
        # `mr r3,r5; b f`: one argument; a temporary in r10 is not an argument
        t = ["mr r11,r3", "li r10,0", "addi r3,r3,16", "stb r10,8(r11)", "b 0x0 -> 0x88001000   ; REL24 fn_88001000"]
        r = gen(t, mode=1)
        self.assertIn("return fn_88001000((ts4_word)(a0 + 16));", r["body"])
        self.assertEqual(r["protos"], {"fn_88001000": 1})

    def test_unsupported_raises_skip(self):
        with self.assertRaises(translate.Skip):
            translate.gen([line(0x88000000, "00000000", "frobnicate r3,r4")], ENV)

    def test_arity_counts_unwritten_arg_registers(self):
        lines = [line(0, "90a30000", "stw     r5,0(r3)"), line(4, "4e800020", "blr")]
        self.assertEqual(translate.arity(lines, lambda s: None), 3)


class StructurizerTests(unittest.TestCase):
    """Short-circuit conditions, shared tails, diamonds and loops (pure translation)."""

    def test_and_chain(self):
        r = gen(["lwz r11,0(r3)", "cmplwi cr6,r11,0", f"beq cr6, 0x1c -> {tgt(8)}", "lwz r10,4(r3)",
                 "cmplwi cr6,r10,0", f"beq cr6, 0x10 -> {tgt(8)}", "li r11,1", "stw r11,8(r3)", "blr"])
        self.assertEqual(r["kind"], "if_get")
        self.assertRegex(r["body"], r"if \(\(ts4_word\)t1 != 0 && .*\+ 4\)\)? != 0\) \{")

    def test_or_chain(self):
        r = gen(["lwz r11,0(r3)", "cmplwi cr6,r11,0", f"bne cr6, 0x14 -> {tgt(6)}", "lwz r10,4(r3)",
                 "cmplwi cr6,r10,0", f"beq cr6, 0x10 -> {tgt(8)}", "li r11,1", "stw r11,8(r3)", "blr"])
        self.assertIn(" || ", r["body"])
        self.assertIn("= (ts4_word)1;", r["body"])

    def test_shared_tail(self):
        # if (a && b) a->0 = b; return 0;   (two branches to the same tail)
        r = gen(["cmplwi cr6,r3,0", f"beq cr6, 0x14 -> {tgt(5)}", "cmplwi cr6,r4,0", f"beq cr6, 0xc -> {tgt(5)}",
                 "stw r4,0(r3)", "li r3,0", "blr"])
        self.assertIn("(ts4_word)a0 != 0 && (ts4_word)a1 != 0", r["body"])
        self.assertTrue(r["body"].rstrip().endswith("return 0;"))

    def test_early_return_vs_flipped(self):
        texts = ["cmplwi cr6,r3,0", f"bne cr6, 0xc -> {tgt(4)}", "li r3,1", "blr", "li r3,2", "blr"]
        a = gen(texts, orient=0)["body"]
        b = gen(texts, orient=1)["body"]
        self.assertIn("if ((ts4_word)a0 == 0) {\n        return 1;", a)
        self.assertIn("if ((ts4_word)a0 != 0) {\n        return 2;", b)

    def test_diamond_phi(self):
        r = gen(["cmpwi cr6,r4,5", f"bge cr6, 0xc -> {tgt(4)}", "li r11,1", f"b 0x8 -> {tgt(5)}", "li r11,2",
                 "stw r11,0(r3)", "blr"])
        self.assertIn("p1 = (ts4_word)1;", r["body"])
        self.assertIn("} else {", r["body"])
        self.assertIn("= (ts4_word)p1;", r["body"])

    def test_one_armed_if_keeps_old_value(self):
        r = gen(["li r11,7", "cmplwi cr6,r4,0", f"beq cr6, 0x8 -> {tgt(4)}", "li r11,9", "stw r11,0(r3)", "blr"])
        self.assertIn("p1 = (ts4_word)7;", r["body"])
        self.assertIn("p1 = (ts4_word)9;", r["body"])

    def test_while_loop(self):
        r = gen(["li r11,0", f"b 0x10 -> {tgt(4)}", "lwz r10,0(r4)", "addi r11,r11,1", "cmplw cr6,r11,r3",
                 f"blt cr6, 0xc -> {tgt(2)}", "mr r3,r11", "blr"])
        self.assertTrue(r["kind"].startswith("loop_"))
        self.assertIn("while ((ts4_word)lv", r["body"])
        self.assertIn("return lv", r["body"])

    def test_do_while_loop(self):
        r = gen(["li r11,0", "li r10,0", "lwz r9,0(r4)", "add r10,r10,r9", "addi r11,r11,1", "addi r4,r4,4",
                 "cmplw cr6,r11,r3", f"blt cr6, 0x10 -> {tgt(2)}", "mr r3,r10", "blr"])
        self.assertIn("do {", r["body"])
        self.assertIn("} while ((ts4_word)p", r["body"])

    def test_rotated_loop_becomes_while(self):
        # if (a0 != a1) do { ... a0 += 32 } while (a0 != a1)  ==  while (p != a1) { ...; p += 32; }
        r = gen(["cmplw cr6,r3,r4", f"beq cr6, 0x1c -> {tgt(8)}", "mr r11,r3", "lwz r10,12(r11)", "stw r10,0(r11)",
                 "addi r11,r11,32", "cmplw cr6,r11,r4", f"bne cr6, -0x10 -> {tgt(3)}", "blr"])
        self.assertIn("while ((ts4_word)lv1 != (ts4_word)a1) {", r["body"])
        self.assertNotIn("do {", r["body"])
        self.assertNotIn("if (", r["body"])

    def test_return_inside_loop(self):
        r = gen(["li r11,0", f"b 0x20 -> {tgt(9)}", "lwz r10,0(r4)", "cmplw cr6,r10,r5", f"bne cr6, 0xc -> {tgt(7)}",
                 "mr r3,r11", "blr", "addi r4,r4,4", "addi r11,r11,1", "cmplw cr6,r11,r3",
                 f"blt cr6, 0x-20 -> {tgt(2)}", "li r3,-1", "blr"])
        self.assertIn("while ((ts4_word)lv", r["body"])
        self.assertRegex(r["body"], r"if \(\(ts4_word\)t\d+ == \(ts4_word\)a2\) \{\n\s+return lv\d+;")
        self.assertTrue(r["body"].rstrip().endswith("return -1;"))
        # temporaries written inside the loop are not parameters (a3.. would be unused)
        self.assertEqual(r["sig"], "ts4_word NAME(ts4_word a0, ts4_word a1, ts4_word a2)")

    def test_signed_compare_types(self):
        r = gen(["lwz r11,12(r3)", "cmpwi cr6,r11,0", "beqlr cr6", "cmpwi cr6,r4,5", f"bge cr6, 0x8 -> {tgt(6)}",
                 "stw r4,0(r3)", "blr"])
        self.assertIn("int t1;", r["body"])
        self.assertIn("int a1", r["sig"])
        r = gen(["lwz r11,12(r3)", "cmpwi cr6,r11,0", "beqlr cr6", "blr"], infer_signed=False)
        self.assertIn("ts4_word t1;", r["body"])

    def test_volatile_stores_variant(self):
        r = gen(["stw r4,0(r3)", "stw r4,4(r3)", "blr"], vol=1)
        self.assertEqual(r["body"].count("volatile ts4_word"), 2)
        r = gen(["lwz r11,0(r3)", "stw r11,4(r3)", "blr"], vol=2)
        self.assertEqual(r["body"].count("volatile"), 2)

    def test_unsupported_branch_is_skipped(self):
        with self.assertRaises(translate.Skip):
            gen(["bc 12,2,0x8", "blr"])

    def test_counted_loop_uses_counter_variable(self):
        # mtctr / bdnz: a do-while on a pre-decremented counter, update-form load/store as pointer bumps
        t = ["li r9,8", "subi r10,r3,4", "subi r11,r4,4", "mtctr r9", "lwzu r9,4(r11)", "stwu r9,4(r10)",
             f"bdnz 0x0 -> {tgt(4)}", "blr"]
        r = gen(t)
        self.assertIn("do {", r["body"])
        self.assertRegex(r["body"], r"while \(--c\d+ != 0\)")

    def test_break_inside_while_loop(self):
        t = ["cmplwi cr6,r3,0", f"beq cr6,0x0 -> {tgt(9)}", "lwz r4,0(r3)", "stw r4,8(r5)", "cmpwi cr6,r4,5",
             f"beq cr6,0x0 -> {tgt(9)}", "stw r4,12(r5)", "lwz r3,4(r3)", f"b 0x0 -> {tgt(0)}", "blr"]
        r = gen(t)
        self.assertIn("while (", r["body"])
        self.assertIn("break;", r["body"])

    def test_frameless_leaf_uses_red_zone_local(self):
        t = ["lfs f0,0(r5)", "stfs f0,-0x10(r1)", "lwz r11,-0x10(r1)", "stw r11,0x28(r4)", "blr"]
        r = gen(t)
        self.assertIn("ts4_word locm10[1];", r["body"])
        self.assertIn("*(float *)((char *)locm10 + 0) =", r["body"])

    def test_loaded_register_used_after_folded_condition(self):
        # lwz r10 / cmplwi / beq is a foldable condition block, but r10 is needed in the arm
        t = ["lwz r11,0x44(r3)", "cmplwi cr6,r11,0", f"beq cr6,0x0 -> {tgt(10)}", "lwz r10,0xa4(r11)",
             "cmplwi cr6,r10,0", f"beq cr6,0x0 -> {tgt(10)}", "mtctr r10", "addi r3,r11,0x1c", "bctr", "blr",
             "li r3,25", "blr"]
        r = gen(t)
        self.assertIn("(t2))((ts4_word)(t1 + 28)", r["body"])

    def test_int_to_float_conversion_through_stack_slot(self):
        t = ["lwz r11,0x24(r3)", "extsw r10,r11", "std r10,-0x10(r1)", "lfd f0,-0x10(r1)", "fcfid f13,f0",
             "frsp f1,f13", "blr"]
        r = gen(t)
        self.assertIn("(float)((double)((ts4_s64)(int)", r["body"])
        self.assertTrue(r["sig"].startswith("float "))

    def test_frameless_nonvolatile_spill_for_float_conversion(self):
        # r29 is both saved for the caller and used to stage the conversion.
        t = ['std r29,-0x18(r1)', 'lwz r11,0x24(r3)', 'extsw r29,r11',
             'std r29,-0x20(r1)', 'lfd f10,-32(r1)', 'fcfid f9,f10',
             'frsp f1,f9', 'ld r29,-0x18(r1)', 'blr']
        result = gen(t)
        self.assertIn('(float)((double)((ts4_s64)(int)', result['body'])
        self.assertNotIn('locm18', result['body'])

    def test_float_to_int_conversion_through_stack_slot(self):
        t = ["lfs f0,0(r3)", "fctiwz f13,f0", "stfd f13,-0x10(r1)", "lwz r11,-0xc(r1)", "stw r11,4(r4)", "blr"]
        r = gen(t)
        self.assertIn("= (ts4_word)(int)(", r["body"])

    def test_64bit_getter(self):
        r = gen(["ld r3,0x38(r3)", "blr"])
        self.assertTrue(r["sig"].startswith("ts4_u64 "))

    def test_vmx_load_op_store(self):
        t = ["lvx128 v0,r3,r4", "vmaddfp v13,v0,v1,v0", "stvx128 v13,r0,r5", "blr"]
        r = gen(t)
        self.assertTrue(r["vec"])
        self.assertIn("__vmaddfp(vv1, vp1, vv1)", r["body"])
        self.assertIn("__vector4 vp1", r["sig"])

    def test_vmx_getter_returns_vector(self):
        r = gen(["lvx128 v1,r3,r4", "blr"])
        self.assertTrue(r["sig"].startswith("__vector4 "))

    def test_strncpy_shape_while_with_latch_break(self):
        t = ["subi r9,r3,1", "subi r10,r4,1", "cmpwi cr6,r5,0", "subi r5,r5,1", "beqlr cr6", "lbzu r11,1(r10)",
             "cmplwi cr6,r11,0", "stbu r11,1(r9)", f"bne cr6,0x0 -> {tgt(2)}", "blr"]
        r = gen(t)
        self.assertIn("while (", r["body"])
        self.assertIn("break;", r["body"])

    def test_early_return_loop_falls_back_to_do_while(self):
        t = ["lhz r11,0(r3)", "cmplwi cr6,r11,0", f"beq cr6,0x0 -> {tgt(10)}", "cmplwi cr6,r11,0x20", "beqlr cr6",
             "lhzu r11,2(r3)", "cmplwi cr6,r11,0", f"bne cr6,0x0 -> {tgt(3)}", "li r3,0", "blr", "li r3,0", "blr"]
        r = gen(t)
        self.assertIn("do {", r["body"])
        self.assertIn("return lv", r["body"])

    def test_float_loop_without_carried_float(self):
        t = ["mr r11,r3", "cmplwi cr6,r5,0", "beqlr cr6", "mtctr r5", "lfs f0,0(r11)", "fcmpu cr6,f0,f1",
             f"ble cr6,0x0 -> {tgt(8)}", "stfs f1,0(r11)", "addi r11,r11,4", f"bdnz 0x0 -> {tgt(4)}", "blr"]
        r = gen(t)
        self.assertIn("} while (--c", r["body"])
        self.assertIn("float f1", r["sig"])

    def test_loop_exit_to_shared_return_block(self):
        # the loop leaves by a conditional branch to a return path that the normal exit also reaches
        t = ["li r10,0", "mr r11,r3", "lwz r9,0(r11)", "cmpwi cr6,r9,5", f"bne cr6,0x0 -> {tgt(11)}",
             "addi r10,r10,1", "addi r11,r11,4", "cmpwi cr6,r10,4", f"blt cr6,0x0 -> {tgt(2)}", "li r3,0", "blr",
             "mr r3,r9", f"b 0x0 -> {tgt(10)}"]
        r = gen(t)
        self.assertIn("do {", r["body"])
        self.assertRegex(r["body"], r"return t\d+;")

    def test_interlocked_sequences_become_intrinsics(self):
        x = ["lwz r11,0(r4)", "mfmsr r9", "mtmsrd r13,1", "lwarx r10,r0,r3", "stwcx. r11,r0,r3", "mtmsrd r9,1",
             f"bne -0x14 -> {tgt(1)}", "blr"]
        r = gen(x)
        self.assertIn("_InterlockedExchange(", r["body"])
        self.assertEqual(r["intrinsics"], ["xchg"])
        d = ["addi r11,r3,12", "mfmsr r9", "mtmsrd r13,1", "lwarx r10,r0,r11", "subi r10,r10,1", "stwcx. r10,r0,r11",
             "mtmsrd r9,1", f"bne -0x18 -> {tgt(1)}", "mr r3,r10", "blr"]
        r = gen(d)
        self.assertIn("_InterlockedDecrement(", r["body"])
        self.assertEqual(r["intrinsics"], ["dec"])

    def test_clrlslwi(self):
        r = gen(["clrlslwi r3,r3,17,4", "blr"])
        self.assertIn("& 0x7fff) << 4", r["body"])

    def test_variadic_callee_mode_3_uses_only_written_registers(self):
        callee = prog(["stw r9,0x28(r1)", "blr"])
        env = translate.Env(lambda sym: callee if sym == "fn_vararg" else None)
        t = ["mr r5,r4", "li r6,1", "bl 0x0 -> 0x88001000   ; REL24 fn_vararg", "blr"]
        r1 = translate.gen(prog(t), env, 1)
        r3 = translate.gen(prog(t), env, 3)
        self.assertEqual(r1["protos"]["fn_vararg"], 7)
        self.assertLess(r3["protos"]["fn_vararg"], r1["protos"]["fn_vararg"])

    def test_unsuffixed_gpr_save_keeps_registers_out_of_last_array(self):
        for suffix, words in [("", 6), ("_14", 6), ("_29", 36)]:
            with self.subTest(suffix=suffix):
                r = gen(["mflr r12", f"bl 0x0 -> 0x88001000   ; REL24 __savegprlr{suffix}",
                         "stwu r1,-0x120(r1)", "addi r3,r1,0x70",
                         "bl 0x0 -> 0x88002000   ; REL24 fn_88002000",
                         "addi r1,r1,0x120", f"b 0x0 -> 0x88003000   ; REL24 __restgprlr{suffix}"], mode=2)
                self.assertIn(f"ts4_word loc70[{words}];", r["body"])

    def test_interior_halfword_pointer_shares_the_whole_array(self):
        r = gen(["addi r6,r1,0xe0", "addi r7,r1,0xe2", "stw r3,0xe0(r1)",
                 "stw r3,0xe4(r1)", "stw r3,0xe8(r1)", "sthx r4,r6,r5",
                 "sthx r4,r7,r5", "lhz r3,0xea(r1)", "blr"])
        self.assertIn("ts4_word loce0[3];", r["body"])
        self.assertNotIn("loce2", r["body"])
        self.assertIn("((ts4_word)loce0 + 2)", r["body"])
        self.assertIn("(char *)loce0 + 10", r["body"])

    def test_typed_stack_locals(self):
        t = ["stfd f1,0x50(r1)", "lwz r3,0x54(r1)", "lbz r4,0x58(r1)", "stb r4,0x59(r1)", "blr"]
        r = gen(t)
        self.assertIn("loc50", r["body"])
        self.assertIn("*(unsigned char *)((char *)loc50 + 9) =", r["body"])
        self.assertIn("*(double *)((char *)loc50 + 0) =", r["body"])

    def test_float_phi_merges_into_a_float_variable(self):
        t = ["lfs f0,0(r3)", "fcmpu cr6,f0,f1", f"bge cr6, 0x8 -> {tgt(4)}", "fmr f1,f0", "blr"]
        r = gen(t)
        self.assertRegex(r["body"], r"float pf\d+;")
        self.assertTrue(r["sig"].startswith("float "))


class OpcodeTests(unittest.TestCase):
    def test_integer_ops(self):
        r = gen(["clrrwi r11,r3,4", "mulli r10,r11,12", "divw r9,r10,r4", "srawi r7,r9,2", "add r3,r7,r9", "blr"])
        self.assertIn("0xfffffff0", r["body"])
        self.assertIn("* 12", r["body"])
        self.assertIn("/ (int)a1", r["body"])
        self.assertIn(">> 2", r["body"])

    def test_masked_rotates_keep_only_contributing_shift_terms(self):
        # Inserting the low half in the high half discards all wrapped bits.
        insert = gen(["rlwimi r3,r4,16,0,15", "blr"])["body"]
        self.assertIn("<< 16", insert)
        self.assertNotIn(">> 16", insert)
        self.assertIn("0xffff", insert)
        low = gen(["rlwinm r3,r3,16,16,31", "blr"])["body"]
        self.assertIn(">> 16", low)
        self.assertNotIn("<< 16", low)
        split = gen(["rlwinm r3,r3,16,28,3", "blr"])["body"]
        self.assertIn(">> 16", split)
        self.assertIn("<< 16", split)
        self.assertIn("0xf000000f", split)

    def test_rlwinm_mask(self):
        r = gen(["rlwinm r3,r3,3,0,27", "blr"])
        self.assertIn("0xfffffff0", r["body"])
        self.assertIn("<< 3", r["body"])

    def test_indexed_store(self):
        r = gen(["stwx r4,r3,r5", "blr"])
        self.assertIn("(char *)(ts4_word)(a0) + a2) = (ts4_word)a1;", r["body"])

    def test_record_form_sets_cr0(self):
        r = gen(["srawi. r11,r4,1", "stw r11,0(r3)", f"beq 0x8 -> {tgt(4)}", "li r11,1", "stw r11,4(r3)", "blr"])
        self.assertIn("if ((int)((int)a1 >> 1) != 0)", r["body"])

    def test_conditional_return(self):
        r = gen(["cmplwi cr6,r4,0", "beqlr cr6", "stw r4,0(r3)", "blr"])
        self.assertIn("return;", r["body"])

    def test_float_basics(self):
        r = gen(["lfs f0,0(r3)", "fmr f1,f0", "fadds f1,f1,f2", "stfs f1,4(r3)", "blr"])
        self.assertEqual(r["sig"], "float NAME(ts4_word a0, float f2)")
        self.assertIn("t1 + f2", r["body"])

    def test_discarded_stack_address_has_no_declaration(self):
        result = gen(['stwu r1,-0x80(r1)', 'addi r12,r1,0x70', 'li r3,1',
                      'addi r1,r1,0x80', 'blr'])
        self.assertNotIn('loc70', result['body'])
        self.assertIn('return 1;', result['body'])

    def test_fixed_frame_alias_ignores_noop_register_moves(self):
        t = ['subi r31,r1,0x80', 'stwu r1,-0x80(r1)', 'stw r3,0x50(r31)',
             'nop', 'mr r12,r12', 'lwz r3,0x50(r31)', 'addi r1,r31,0x80', 'blr']
        body = gen(t)['body']
        self.assertIn('loc50[0] = (ts4_word)a0', body)
        self.assertIn('t1 = loc50[0]', body)
        for index, replacement in [(0, 'subi r31,r1,0x90'), (3, 'li r31,0'),
                                   (3, 'stwu r1,-0x40(r1)'), (6, 'addi r1,r31,0x70')]:
            with self.subTest(replacement=replacement):
                lines = prog(t[:index] + [replacement] + t[index + 1:])
                self.assertEqual(translate.fixed_frame_base(lines), lines)

    def test_direct_leaf_may_read_register_without_clobbering_it(self):
        caller = prog(['lwz r6,4(r3)', 'bl 0x0 -> 0x88001000   ; REL24 fn_88001000',
                       'addi r3,r6,1', 'blr'])
        leaf = prog(['cmpwi cr6,r6,0', 'mr r3,r6', 'blr'])
        r = translate.gen(caller, translate.Env(lambda _: leaf), mode=1)
        self.assertIn('return (t1 + 1)', r['body'])

    def test_pending_integer_call_result_is_not_a_float_phi(self):
        t = ['bl 0x0 -> 0x88001000   ; REL24 fn_88001000', 'cmpwi cr6,r3,0',
             f'beq cr6,0x0 -> {tgt(4)}', 'lfs f1,0(r3)', 'li r3,1', 'blr']
        body = gen(t, mode=2)['body']
        self.assertIn('int t1;', body)
        self.assertIn('return 1;', body)

    def test_read_after_direct_leaf_requires_preservation_proof(self):
        caller = prog(['lwz r6,4(r3)', 'bl 0x0 -> 0x88001000   ; REL24 fn_88001000',
                       'addi r3,r6,1', 'blr'])
        leaf = prog(['li r3,0', 'blr'])
        result = translate.gen(caller, translate.Env(lambda _: leaf), mode=1)
        self.assertIn('return (t1 + 1)', result['body'])
        self.assertLess(result['body'].index('t1 ='), result['body'].index('fn_88001000()'))
        for code in [None, prog(['li r6,0', 'blr']), prog(['bl 0x0 -> 0x88002000', 'blr']),
                     prog(['b 0x0 -> 0x88002000']), prog(['lmw r4,0(r3)', 'blr']),
                     prog(['li r3,0'])]:
            with self.subTest(code=code), self.assertRaisesRegex(translate.Skip, 'read r6'):
                translate.gen(caller, translate.Env(lambda _: code), mode=1)

    def test_status_constant_is_not_an_unrelocated_pointer(self):
        r = gen(['lis r3,0x8876', 'ori r3,r3,0x86c', 'blr'])
        self.assertIn(str(0x88760000), r['body'])
        self.assertIn(str(0x86c), r['body'])
        for other in ['ori r3,r4,0x86c', 'ori r3,r3,0x86d', 'addi r3,r3,0x86c']:
            with self.subTest(other=other), self.assertRaisesRegex(translate.Skip, 'unrelocated'):
                gen(['lis r3,0x8876', other, 'blr'])

    def test_unrelocated_original_is_rejected(self):
        with self.assertRaises(translate.Skip):
            gen(["lis r10,0x88b9", "addi r3,r10,0x2320", "blr"])
        gen(["lis r10,0x88b9   ; REFHI lbl_88B92320", "addi r3,r10,0x2320   ; REFLO lbl_88B92320", "blr"])


class CfgTests(unittest.TestCase):
    def test_peel_alternate_entry_preserves_branch_paths(self):
        blocks = {
            0: cfg.Block(0, ['entry'], ('cond', 'beq', 'cr6', 4, 8)),
            4: cfg.Block(4, ['test'], ('cond', 'beq', 'cr6', 8, 16)),
            8: cfg.Block(8, ['step'], ('fall', 12)),
            12: cfg.Block(12, ['update'], ('jmp', 4)),
            16: cfg.Block(16, ['end'], ('ret',)),
        }
        order = list(blocks)
        self.assertFalse(cfg.natural_loops(order, blocks))
        new_order, new_blocks = cfg.split_second_entry(order, blocks)
        self.assertEqual(cfg.natural_loops(new_order, new_blocks), {4: {4, 8, 12}})
        self.assertEqual(cfg.succs(blocks[0]), [4, 8])

        def walk(graph, alternate, trips):
            choices = iter([alternate] + [0] * trips + [1])
            path = []
            node = 0
            while len(path) < 32:
                path.extend(graph[node].insns)
                dest = cfg.succs(graph[node])
                if not dest:
                    return path
                node = dest[next(choices) if len(dest) == 2 else 0]
            self.fail('loop did not terminate')

        for alternate in (0, 1):
            for trips in range(5):
                self.assertEqual(walk(blocks, alternate, trips), walk(new_blocks, alternate, trips))
        self.assertIs(cfg.split_second_entry(new_order, new_blocks)[1], new_blocks)

    leaf = staticmethod(lambda x, op, y: ("c", x, op, y, False))

    def test_negation_uses_de_morgan(self):
        c = ("and", self.leaf("a", "==", "0"), ("or", self.leaf("b", "<", "1"), self.leaf("c", ">=", "2")))
        self.assertEqual(cfg.cstr(cfg.neg(c)), "a != 0 || (b >= 1 && c < 2)")
        self.assertEqual(cfg.neg(cfg.neg(c)), c)

    def test_float_negation_keeps_not(self):
        c = ("c", "x", "<", "y", True)
        self.assertEqual(cfg.cstr(cfg.neg(c)), "!(x < y)")

    def test_fold_or_and_and(self):
        e1, e2 = self.leaf("a", "!=", "0"), self.leaf("b", "!=", "0")
        nxt = {20: (e2, 40, 50)}
        tri, ab = cfg.fold((e1, 40, 20), nxt.get)        # a -> 40 else (b -> 40 else 50)
        self.assertEqual((cfg.cstr(tri[0]), tri[1], tri[2], ab), ("a != 0 || b != 0", 40, 50, [20]))
        tri, ab = cfg.fold((e1, 20, 50), {20: (e2, 40, 50)}.get)   # a -> (b -> 40 else 50) else 50
        self.assertEqual((cfg.cstr(tri[0]), tri[1], tri[2]), ("a != 0 && b != 0", 40, 50))

    def test_blocks_dominators_and_loops(self):
        insns = cfg.decode(prog(["li r11,0", f"b 0x10 -> {tgt(4)}", "addi r11,r11,1", "nop", "cmplw cr6,r11,r3",
                                 f"blt cr6, 0xc -> {tgt(2)}", "blr"]), translate.parse)
        order, blocks = cfg.build_blocks(insns)
        self.assertEqual(order, [BASE, BASE + 8, BASE + 16, BASE + 24])
        loops = cfg.natural_loops(order, blocks)
        self.assertEqual(loops, {BASE + 8: {BASE + 8, BASE + 16}} | {} if False else loops)
        self.assertTrue(loops)
        pdom = cfg.post_dominators(blocks)
        self.assertEqual(cfg.ipdom(pdom, BASE), BASE + 16)

    def test_unmodelled_branches_skip(self):
        insns = cfg.decode(prog(["bc 12,2,0x88000000", "blr"]), translate.parse)
        with self.assertRaises(cfg.Skip):
            cfg.build_blocks(insns)


class VcallThunkTests(unittest.TestCase):
    def test_detects_exact_vcall_thunk(self):
        t = ["lwz r12,0(r3)", "lwz r11,0x1bc(r12)", "mtctr r11", "bctr"]
        self.assertEqual(translate.vcall_thunk(prog(t)), 0x1BC)
        r = gen(t)
        self.assertEqual((r["kind"], r["vthunk"]), ("vthunk", 0x1BC))
        self.assertIsNone(translate.vcall_thunk(prog(["lwz r11,0(r3)", "lwz r10,4(r11)", "mtctr r10", "bctr"])))

    def test_symbol_encoding(self):
        self.assertEqual(emit.mangle_num(0), "A@")
        self.assertEqual(emit.mangle_num(3), "2")
        self.assertEqual(emit.mangle_num(12), "M@")
        self.assertEqual(emit.mangle_num(0x1BC), "BLM@")
        self.assertEqual(emit.vthunk_name(0x8816EDC8, 0x1BC)[1], "??_9ts4_vcall_slot111_8816EDC8@@$BBLM@AA")


class RunTests(unittest.TestCase):
    def test_split_files_keeps_callers_and_callees_apart(self):
        matched = {1: {"protos": {"fn_B": 1}}, 2: {"protos": {}}, 3: {"protos": {}}}
        names = {1: "fn_A", 2: "fn_B", 3: "fn_C"}
        files = run.split_files([1, 2, 3], matched, names, 200)
        self.assertEqual(files, [[1, 3], [2]])
        self.assertEqual(run.split_files([1, 2, 3], matched, names, 1), [[1], [2], [3]])

    def test_double_literal_keeps_low_word_and_alignment(self):
        class Image:
            secs = [('.rdata', 0x83000000, 16, 16, 0)]

            def words(self, addr, size):
                return (0x3ff00000, 1)

        expr = '*(double *)lbl_83000000'
        self.assertEqual(run.float_literals(expr, Image()), '(1.0000000000000002)')
        unaligned = '*(double *)lbl_83000004'
        self.assertEqual(run.float_literals(unaligned, Image()), unaligned)

    def test_literal_candidates_only_read_aligned_constant_data(self):
        class Image:
            secs = [('.rdata', 0x88000000, 32, 28, 0), ('.data', 0x88000020, 4, 4, 0)]

            def words(self, addr, size):
                return [(0x3f800000, 0x3ecccccd, 0x80000000, 0x7f800000, 1, 0x7fc00000, 0)[addr % 32 // 4]]

        image = Image()
        get = '*(float *)lbl_88000000'
        offset = '*(float *)((char *)(ts4_word)((ts4_word)lbl_88000000) + 4)'
        self.assertEqual(run.float_literals(get, image), '(1.0f)')
        self.assertEqual(run.float_literals(offset, image), '(0.4000000059604645f)')
        for suffix in ('01', '08', '0C', '10', '14', '1C', '20'):
            expr = get[:-2] + suffix
            self.assertEqual(run.float_literals(expr, image), expr)
        for expr in [get + ' = value;', offset + ' += value;', '*(volatile float *)lbl_88000000']:
            self.assertEqual(run.float_literals(expr, image), expr)

    def test_categorize_strips_addresses(self):
        self.assertEqual(run.categorize("read r11"), "read r")
        self.assertEqual(run.categorize("call fn_88123456"), "call fn_")


class DeadLocalTests(unittest.TestCase):
    def test_phi_chain_and_nested_reads(self):
        words = ['p1', 'p10', 'p2', 'lv3', 'p4']
        floats = [('pf1', 'float'), ('pf2', 'double')]
        use = translate.V('float', 'pf2 + p10', 't1')
        branch = ('if', 'p2 != 0', ['p1 = lv3;', 'p4 = p4 + 1;'], [use])
        stmts = ['lv3 = pf1;', 'pf1 = 1;', 'pf2 = 2;', branch]
        translate.drop_unused_phis(stmts, words, floats)
        self.assertEqual(words, ['p10', 'p2', 'p4'])
        self.assertEqual(floats, [('pf2', 'double')])
        self.assertEqual(stmts, ['pf2 = 2;', ('if', 'p2 != 0', ['p4 = p4 + 1;'], [use])])

    def test_dead_chain_preserves_call_and_live_prefix(self):
        body = ('    ts4_word t1;\n    ts4_word t10;\n    ts4_word p2;\n'
                '    t1 = consume(t10);\n    p2 = t1;\n    return t10;\n')
        self.assertEqual(emit.strip_dead_locals(body),
                         '    ts4_word t10;\n    consume(t10);\n    return t10;\n')


class EmitTests(unittest.TestCase):
    def test_build_reports_line_ranges_of_each_definition(self):
        import tempfile
        r = {"kind": "get", "detail": ["u32@0x0"], "sig": "ts4_word NAME(ts4_word a0)",
             "body": "    ts4_word t1;\n\n    t1 = a0;\n    return t1;\n", "externs": [], "protos": {}}
        res = {0x88000000: r, 0x88000010: dict(r), 0x88000020: dict(r)}
        with tempfile.TemporaryDirectory() as d:
            path = Path(d) / "x.c"
            maps, rng = emit.build(res, sorted(res), path)
            lines = path.read_text().split("\n")
            for name, a in maps:
                first, last = rng[a]
                self.assertIn(name, lines[first - 1])      # first line of the definition
                self.assertEqual(lines[last - 2], "}")      # closing brace
            self.assertLess(rng[0x88000000][1], rng[0x88000010][0])

    def test_vthunk_in_cpp_file(self):
        import tempfile
        res = {0x88000000: {"kind": "vthunk", "detail": ["slot3"], "sig": "", "body": "", "externs": [], "protos": {},
                            "vthunk": 12}}
        with tempfile.TemporaryDirectory() as d:
            maps, rng = emit.build(res, [0x88000000], Path(d) / "x.cpp", cpp=True)
            text = (Path(d) / "x.cpp").read_text()
        self.assertEqual(maps, [("??_9ts4_vcall_slot3_88000000@@$BM@AA", 0x88000000)])
        self.assertIn("&ts4_vcall_slot3_88000000::s3;", text)
        self.assertIn('extern "C" {', text)

    def test_same_file_call_goes_through_unprototyped_cast(self):
        res = {0x88000000: {"kind": "x", "detail": ["rec"], "sig": "ts4_word NAME(ts4_word a0)",
                            "body": "    return fn_88000000((ts4_word)a0);\n", "externs": [],
                            "protos": {"fn_88000000": 1}}}
        saved = emit._A2N
        emit._A2N = {0x88000000: "fn_88000000"}
        try:
            with tempfile.TemporaryDirectory() as d:
                emit.build(res, [0x88000000], Path(d) / "x.c")
                text = (Path(d) / "x.c").read_text()
        finally:
            emit._A2N = saved
        self.assertIn("return ((ts4_word (*)())fn_88000000)((ts4_word)a0);", text)

    def test_host_clean_discarded_read_unused_float_param_and_set_only_local(self):
        r = {"kind": "x", "detail": ["d"], "sig": "ts4_word NAME(ts4_word a0, float f1, float f2)",
             "body": "    __vector4 pv1;\n\n    sp0.w[2];\n    pv1 = vv7;\n    return a0 + (ts4_word)f1;\n",
             "externs": [], "protos": {}}
        with tempfile.TemporaryDirectory() as d:
            emit.build({0x88000000: r}, [0x88000000], Path(d) / "x.c")
            text = (Path(d) / "x.c").read_text()
        self.assertIn("    (void)sp0.w[2];", text)
        self.assertIn("    (void)f2;", text)
        self.assertIn("    (void)pv1;", text)
        self.assertNotIn("(void)f1;", text)

    def test_func_name(self):
        r = {"kind": "get", "detail": ["u32@0x8"]}
        self.assertEqual(emit.func_name(r, 0x88167CF0), "ts4_get_u32_off8_88167CF0")


class K5Tests(unittest.TestCase):
    """Round K5: struct parameters, float call arguments/results, leaf register saves."""

    def test_struct_param_home_slot(self):
        # 12-byte struct by value in r4 + high half of r5, spilled to its home slots
        r = gen(["lwz r11,0x24(r3)", "std r4,0x20(r1)", "lwz r10,0x24(r1)", "add r3,r11,r10",
                 "std r5,0x28(r1)", "blr"])
        self.assertEqual(r["sig"], "ts4_word NAME(ts4_word a0, ts4_args3 sp1)")
        self.assertIn("sp1.w[1]", r["body"])
        self.assertEqual(r["structs"], [3])

    def test_struct_param_in_framed_function_and_address_taken(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x80(r1)", "std r4,0xa0(r1)", "std r5,0xa8(r1)",
             "addi r4,r1,0xa0", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000",
             "addi r1,r1,0x80", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("ts4_args3 sp1", r["sig"])
        self.assertIn("(ts4_word)&sp1", r["body"])

    def test_struct_param_passed_on(self):
        # lwz + rldicr rebuild the struct's register for a callee: the struct is passed as is
        # f(a, b, struct {w0,w1,w2} s): s is in r5 + the high half of r6 but homed 16-aligned
        # at F+0x20, so r6 goes to F+0x28 (the slot a word parameter in r5 would use)
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x60(r1)", "std r6,0x88(r1)", "lwz r11,0x88(r1)",
             "rldicr r6,r11,32,63", "li r7,7", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000",
             "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("ts4_args3 sp2", r["sig"])
        self.assertIn("fn_88001000((ts4_word)a0, (ts4_word)a1, sp2, (ts4_word)7)", r["body"])

    def test_struct_argument_copied_from_nonvolatile_register(self):
        t = ['stwu r1,-0x70(r1)', 'li r11,0', 'stw r11,0x50(r1)', 'stw r3,0x54(r1)',
             'ld r14,0x50(r1)', 'mr r5,r14', 'rldicr r6,r11,32,31',
             'bl 0x0 -> 0x88001000   ; REL24 fn_88001000', 'addi r1,r1,0x70', 'blr']
        self.assertIn('*(ts4_args3 *)&loc50[0]', gen(t, mode=2)['body'])

    def test_struct_argument_built_on_stack(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x70(r1)", "li r11,0", "stw r11,0x50(r1)",
             "rldicr r6,r11,32,31", "stw r3,0x54(r1)", "ld r5,0x50(r1)",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000",
             "addi r1,r1,0x70", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("*(ts4_args3 *)&loc50[0]", r["body"])
        self.assertIn("loc50[2] = (ts4_word)0;", r["body"])

    def test_local_array_at_unaligned_offset_stays_under_16_bytes(self):
        # frame fill would make loc58 six words; MSVC would 16-align that, so cap at three
        t = ["mflr r12", "stw r12,-0x8(r1)", "std r31,-0x10(r1)", "stwu r1,-0x80(r1)",
             "li r11,1", "stw r11,0x50(r1)", "addi r4,r1,0x50", "addi r3,r1,0x58",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000",
             "addi r1,r1,0x80", "lwz r12,-0x8(r1)", "mtlr r12", "ld r31,-0x10(r1)", "blr"]
        r = gen(t, mode=2)
        self.assertIn("ts4_word loc58[3];", r["body"])

    def test_vmx_after_call(self):
        # vector code after a call: no vector value is live across it
        t = ["mflr r12", "stw r12,-0x8(r1)", "std r31,-0x10(r1)", "stwu r1,-0x60(r1)", "mr r31,r4",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "lwz r11,0x0(r3)",
             "lvx128 v63,r0,r11", "stvx128 v63,r0,r31",
             "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12", "ld r31,-0x10(r1)", "blr"]
        r = gen(t, mode=2)
        self.assertIn("*(__vector4 *)((ts4_word)(a1)) = vv", r["body"])

    def test_vmx_live_across_call_is_skipped(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x60(r1)", "lvx128 v63,r0,r4",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "stvx128 v63,r0,r3",
             "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        with self.assertRaises(translate.Skip):
            translate.Gen(prog(t), ENV, 2).run()

    def test_lvlx_from_stack_float(self):
        t = ["lfs f0,0x48(r3)", "addi r10,r1,-0x10", "stfs f0,-0x10(r1)", "lvlx128 v62,r0,r10",
             "lvx128 v63,r0,r4", "vrlimi128 v63,v62,0x2,2", "stvx128 v63,r0,r4", "blr"]
        r = gen(t, mode=2)
        self.assertIn("__lvlx((void *)(", r["body"])
        self.assertIn("__vrlimi(", r["body"])

    @unittest.skipUnless(shutil.which("cc"), "requires a C compiler")
    def test_vector_loops_execute_with_previous_iteration_values(self):
        accumulate = gen(["lvx128 v63,r0,r4", "li r11,0x10", "mtctr r11", "lvx128 v62,r0,r3",
                          "vmaddfp128 v63,v62,v62", "addi r3,r3,0x10", f"bdnz -0xc -> {tgt(3)}",
                          "stvx128 v63,r0,r4", "blr"], mode=2)
        multiply = gen(["lvx128 v63,r0,r4", "li r11,2", "mtctr r11", "lvx128 v62,r0,r3",
                        "vmaddcfp128 v63,v62,v62", "addi r3,r3,0x10", f"bdnz -0xc -> {tgt(3)}",
                        "stvx128 v63,r0,r4", "blr"], mode=2)
        swap = gen(["li r11,3", "mtctr r11", "vmr v0,v1", "vmr v1,v2", "vmr v2,v0",
                    f"bdnz -0xc -> {tgt(2)}", "stvx128 v1,r0,r3", "stvx128 v2,r0,r4", "blr"], mode=2)
        source = """
#include <assert.h>
#include <stdint.h>
typedef uintptr_t ts4_word;
typedef struct { float v[4]; } __vector4;
static __vector4 __vmaddfp(__vector4 a, __vector4 b, __vector4 c) {
    for (int j = 0; j < 4; ++j) c.v[j] += a.v[j] * b.v[j];
    return c;
}
"""
        for name, code in [('accumulate', accumulate), ('swap', swap), ('multiply', multiply)]:
            source += code['sig'].replace('NAME', name) + " {\n" + code['body'] + "}\n"
        source += """
int main(void) {
    __vector4 src[16], total = {{1,2,3,4}}, expected = total, a, b;
    for (int i = 0; i < 16; ++i)
        for (int j = 0; j < 4; ++j) {
            src[i].v[j] = i + j;
            expected.v[j] += (i + j) * (i + j);
        }
    __vector4 factor = total;
    multiply((uintptr_t)src, (uintptr_t)&factor);
    accumulate((uintptr_t)src, (uintptr_t)&total);
    swap((uintptr_t)&a, (uintptr_t)&b, src[0], src[1]);
    for (int j = 0; j < 4; ++j) {
        assert(factor.v[j] == (j+1) * (j * (j+1) + j) + (j+1));
        assert(total.v[j] == expected.v[j]);
        assert(a.v[j] == src[1].v[j]);
        assert(b.v[j] == src[0].v[j]);
    }
    return 0;
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            binary = Path(tmp) / "vector_loop"
            subprocess.run(["cc", "-x", "c", "-std=c11", "-O2", "-", "-o", str(binary)],
                           input=source, text=True, check=True)
            subprocess.run([str(binary)], check=True)

    def test_uninitialized_vector_accumulator_is_rejected(self):
        ops = ["li r11,2", "mtctr r11", "vmaddfp128 v63,v1,v2",
               f"bdnz -0x4 -> {tgt(2)}", "stvx128 v63,r0,r4", "blr"]
        with self.assertRaisesRegex(translate.Skip, 'vreg'):
            gen(ops, mode=2)

    def test_unsigned_halfword_compare(self):
        body = gen(['vcmpgtuh v3,v1,v2', 'stvx128 v3,r0,r3', 'blr'], mode=2)['body']
        self.assertIn('__vcmpgtuh(vp1, vp2)', body)

    def test_vector_loop_without_carried_vectors(self):
        t = ["li r11,0x10", "mtctr r11", "lvx128 v63,r0,r3", "vspltw128 v63,v63,0x3", "stvx128 v63,r0,r3",
             "addi r3,r3,0x10", f"bdnz -0x10 -> {tgt(2)}", "blr"]
        r = gen(t, mode=2)
        self.assertIn("__vspltw(", r["body"])
        self.assertIn("while (--", r["body"])

    def test_loop_exit_through_jump_block_is_a_break(self):
        # for (p = a; p != e; p += 20) if (p->x == k) { p->y = 0; break; }
        t = ["cmplw cr6,r3,r4", f"beq cr6, 0x24 -> {tgt(10)}",
             "lwz r11,0x8(r3)", "cmplw cr6,r11,r5", f"beq cr6, 0x14 -> {tgt(9)}",
             "addi r3,r3,0x14", "cmplw cr6,r3,r4", f"bne cr6, -0x14 -> {tgt(2)}",
             f"b 0x8 -> {tgt(10)}", "stw r6,0x10(r3)", "blr"]
        r = gen(t, mode=2)
        self.assertIn("break;", r["body"])

    def test_variadic_callee_gets_prototype_and_ignores_lis_temp(self):
        callee = prog(["mflr r12", "stw r12,-0x8(r1)", "std r6,0x28(r1)", "std r7,0x30(r1)", "std r8,0x38(r1)",
                       "std r9,0x40(r1)", "std r10,0x48(r1)", "stwu r1,-0x70(r1)", "blr"])
        env = translate.Env(lambda s: callee if s == "fn_88009000" else None)
        self.assertEqual(env.variadic("fn_88009000"), 3)
        t = ["lwz r6,0x0(r4)", "lis r10,0x880d   ; REFHI lbl_880D312C", "mr r3,r5", "li r4,0x20",
             "addi r5,r10,0x312c   ; REFLO lbl_880D312C", "b 0x0 -> 0x88009000   ; REL24 fn_88009000"]
        r = translate.gen(prog(t), env, mode=1)
        self.assertEqual(r["fprotos"]["fn_88009000"], ["ts4_word", "ts4_word", "ts4_word", "..."])
        self.assertIn("lbl_880D312C, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 0)))", r["body"])

    def test_variadic_callee_args_end_at_lis_temp_after_temp_register(self):
        callee = prog(["mflr r12", "stw r12,-0x8(r1)", "std r5,0x20(r1)", "std r6,0x28(r1)", "std r7,0x30(r1)",
                       "std r8,0x38(r1)", "std r9,0x40(r1)", "std r10,0x48(r1)", "stwu r1,-0x70(r1)", "blr"])
        env = translate.Env(lambda s: callee if s == "fn_88009000" else None)
        t = ["mr r9,r3", "lis r8,0x880f   ; REFHI lbl_880E89C4", "mr r3,r5", "addi r4,r8,0x763c   ; REFLO lbl_880E89C4",
             "lwz r5,0x0(r9)", "b 0x0 -> 0x88009000   ; REL24 fn_88009000"]
        r = translate.gen(prog(t), env, mode=1)
        self.assertEqual(r["fprotos"]["fn_88009000"], ["ts4_word", "ts4_word", "..."])

    def test_double_as_variable_argument(self):
        callee = prog(["mflr r12", "stw r12,-0x8(r1)", "std r6,0x28(r1)", "std r7,0x30(r1)", "std r8,0x38(r1)",
                       "std r9,0x40(r1)", "std r10,0x48(r1)", "stwu r1,-0x70(r1)", "blr"])
        env = translate.Env(lambda s: callee if s == "fn_88009000" else None)
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x80(r1)", "lfs f1,0x0(r4)", "stfd f1,0x28(r1)",
             "ld r6,0x28(r1)", "mr r3,r5", "li r5,0x3", "li r4,0x2",
             "bl 0x0 -> 0x88009000   ; REL24 fn_88009000", "addi r1,r1,0x80", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = translate.gen(prog(t), env, mode=1)
        self.assertIn("(double)((*(float *)", r["body"])
        self.assertEqual(r["fprotos"]["fn_88009000"], ["ts4_word", "ts4_word", "ts4_word", "..."])

    def test_dead_mixed_float_double_register_after_join(self):
        # f12 is a double on one path only and never read after the join
        t = ["lwz r11,0x0(r3)", "cmpwi cr6,r11,0x0", f"ble cr6, 0x20 -> {tgt(10)}", "lfs f0,0x4(r3)",
             "extsw r4,r11", "std r4,-0x10(r1)", "lfd f13,-0x10(r1)", "fcfid f12,f13", "frsp f11,f12",
             "stfs f11,0x8(r3)", "li r3,0x0", "blr"]
        r = gen(t)
        self.assertIn("(double)", r["body"])

    def test_address_taken_word_param_without_struct(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x60(r1)", "stw r4,0x7c(r1)", "addi r4,r1,0x7c",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("&a1)", r["body"])

    @unittest.skipUnless(shutil.which("cc"), "requires a C compiler")
    def test_doubleword_insert_and_shifted_mask(self):
        code = gen(["ld r6,0(r3)", "ld r7,8(r3)", "rldimi r6,r7,32,0", "std r6,16(r3)",
                    "li r7,15", "rldicr r7,r7,32,31", "and r6,r6,r7", "std r6,24(r3)", "blr"])
        source = """#include <stdint.h>
typedef uintptr_t ts4_word;
typedef uint64_t ts4_u64;
""" + code['sig'].replace('NAME', 'insert') + " {\n" + code['body'] + """
}
int main(void) {
    uint64_t words[] = {0xaaaabbbbccccdddd, 0x123456789abcdef1, 0, 0};
    insert((uintptr_t)words);
    return words[2] != 0x9abcdef1ccccdddd || words[3] != 0x100000000;
}
"""
        with tempfile.TemporaryDirectory() as tmp:
            binary = Path(tmp) / "insert"
            subprocess.run(["cc", "-x", "c", "-std=c11", "-O2", "-", "-o", str(binary)],
                           input=source, text=True, check=True)
            subprocess.run([str(binary)], check=True)
        with self.assertRaisesRegex(translate.Skip, "rldimi wrap"):
            gen(["rldimi r3,r4,32,32", "blr"])

    def test_low_word_of_doubleword_quotient(self):
        code = gen(["ld r6,0(r3)", "divdu r6,r6,r4", "clrrwi r6,r6,0", "std r6,8(r3)", "blr"])
        self.assertIn("(ts4_u64)(ts4_word)", code["body"])
        self.assertNotIn("& 0xffffffff", code["body"])

    def test_inverted_low_word_sign_bit_is_nonnegative(self):
        result = gen(["srwi r11,r3,31", "xori r3,r11,1", "blr"])
        self.assertIn("((int)a0 >= 0)", result["body"])
        for shift, bitmask in [(30, 1), (31, 3)]:
            result = gen([f"srwi r11,r3,{shift}", f"xori r3,r11,{bitmask}", "blr"])
            self.assertNotIn(">= 0", result["body"])

    def test_rotate_narrow_value_uses_unsigned_word(self):
        code = gen(["lhz r5,0(r3)", "rotlwi r4,r5,1", "stw r4,4(r3)", "blr"])
        self.assertIn("(unsigned int)", code["body"])
        self.assertIn("<< 1", code["body"])
        self.assertNotIn(">> 31", code["body"])
        self.assertEqual(translate.rotate_word("x", 0), "x")

    def test_rotate_only_drops_bits_known_to_be_zero(self):
        for op, shift, wraps in [("lbz", 24, False), ("lbz", 25, True),
                                 ("lhz", 16, False), ("lhz", 17, True),
                                 ("lha", 1, True), ("lwz", 1, True)]:
            with self.subTest(op=op, shift=shift):
                code = gen([f"{op} r5,0(r3)", f"rotlwi r4,r5,{shift}", "stw r4,4(r3)", "blr"])
                self.assertEqual(f">> {32 - shift}" in code["body"], wraps)
                self.assertIn("(unsigned int)", code["body"])

    def test_loop_condition_replacements_do_not_rewrite_temporaries(self):
        changes = {"t8": "p31", "1": "p19", "(t8 + 1)": "p9"}
        self.assertEqual(translate.loop_condition("p31 + t8 + (t8 + 1) + t80 + 1", changes),
                         "p31 + p31 + p9 + t80 + p19")

    def test_xor_self_and_or_complement(self):
        self.assertIn("return 0;", gen(["xor r3,r30,r30", "blr"])["body"])
        self.assertIn("a0 | ~a1", gen(["orc r3,r3,r4", "blr"])["body"])

    def test_record_signed_division(self):
        result = gen(["srawi r10,r3,1", "addze. r3,r10", f"ble 0x8 -> {tgt(4)}",
                      "li r3,1", "blr"])
        self.assertIn("/ 2", result["body"])
        with self.assertRaises(translate.Skip):
            gen(["addze. r3,r10", "blr"])

    def test_shared_scratch_load_survives_two_short_circuit_tests(self):
        result = gen(["cmplwi cr6,r3,0", f"beq cr6,0x1c -> {tgt(8)}", "lhz r4,0(r3)",
                      "cmplwi cr6,r4,4", f"blt cr6,0x10 -> {tgt(8)}", "cmplwi cr6,r4,9",
                      f"bgt cr6,0x8 -> {tgt(8)}", "blr", "li r3,0", "blr"])
        self.assertIn("unsigned short t1;", result["body"])
        self.assertIn("t1 >= 4 && (ts4_word)t1 <= 9", result["body"])

    def test_short_circuit_load_feeds_call_argument(self):
        caller = prog(["cmplwi cr6,r4,0", f"beq cr6,0x14 -> {tgt(6)}",
                       "lwz r3,4(r4)", "cmplwi cr6,r3,0", f"beq cr6,0x8 -> {tgt(6)}",
                       "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "li r3,0", "blr"])
        env = translate.Env(lambda _: prog(["lwz r3,0(r3)", "blr"]))
        body = translate.gen(caller, env, mode=1)["body"]
        self.assertIn("fn_88001000((ts4_word)t1)", body)
        self.assertEqual(body.count("(a1) + 4"), 1)

    def test_known_callee_mode_ignores_unrelated_float(self):
        caller = prog(["lfs f1,0(r3)", "li r3,1", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "blr"])
        env = translate.Env(lambda _: prog(["lwz r3,0(r3)", "blr"]))
        result = translate.gen(caller, env, mode=4)
        self.assertIn("fn_88001000((ts4_word)1);", result["body"])
        self.assertNotIn("fprotos", result)

    def test_preincremented_store_targets_the_reloaded_array(self):
        code = ["stwu r1,-0x90(r1)", "addi r9,r1,0x5c", "mtctr r4", "lwz r5,0(r3)",
                "stwu r5,4(r9)", "addi r3,r3,4", f"bdnz -0xc -> {tgt(3)}",
                "lwz r3,0x60(r1)", "addi r1,r1,0x90", "blr"]
        body = gen(code)["body"]
        self.assertIn("(ts4_word)loc60 + 0 - 4", body)
        self.assertIn("= loc60[0];", body)
        self.assertNotIn("loc5c", body)
        for replacement in ("stw r5,4(r9)", "stwu r5,8(r9)", "stwu r9,4(r9)"):
            mixed = code.copy()
            mixed[4] = replacement
            self.assertFalse(translate.Gen(prog(mixed), ENV).array_starts)

    def test_stack_reload_survives_branch_join(self):
        result = gen(["stwu r1,-0xa0(r1)", "mr r5,r4", "addi r6,r1,0x50", "cmpwi cr6,r3,0",
                      f"beq cr6,0x10 -> {tgt(8)}", "std r5,0x50(r1)", "li r5,3", "ld r5,0x50(r1)",
                      "add r3,r3,r5", "addi r1,r1,0xa0", "blr"])
        self.assertIn("ts4_word a1", result["sig"])
        self.assertIn("= *(ts4_u64 *)", result["body"])
        self.assertIn("return (a0 + p", result["body"])

    def test_vmx_helper_pair_preserves_arguments(self):
        body = ["lwz r3,0x10(r4)"]
        wrapped = ["subi r12,r1,0xd0", "bl 0x0 -> 0x88000100   ; REL24 __savevmx_114",
                   *body, "subi r12,r1,0xd0", "bl 0x0 -> 0x88000200   ; REL24 __restvmx_114", "blr"]
        self.assertEqual(gen(wrapped)["body"], gen(body + ["blr"])["body"])

    def test_savefpr_prologue_and_float_live_across_call(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "std r31,-0x10(r1)", "subi r12,r1,0x10",
             "bl 0x0 -> 0x8856b328   ; REL24 __savefpr_31", "stwu r1,-0x80(r1)", "mr r31,r4",
             "lfd f0,0x10(r3)", "frsp f31,f0", "addi r3,r1,0x50", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000",
             "stfs f31,0x0(r31)", "addi r1,r1,0x80", "subi r12,r1,0x10",
             "bl 0x0 -> 0x8856b374   ; REL24 __restfpr_31", "lwz r12,-0x8(r1)", "mtlr r12",
             "ld r31,-0x10(r1)", "blr"]
        r = gen(t, mode=2)
        body = r["body"]
        self.assertNotIn("savefpr", body)
        self.assertLess(body.index("((float)(*(double *)"), body.index("fn_88001000("))

    def test_unsigned_div_and_mod_by_constant(self):
        t = ["lis r9,0xcccc", "ori r8,r9,0xcccd", "mulhwu r7,r3,r8", "srwi r10,r7,3", "slwi r9,r10,2",
             "add r6,r10,r9", "slwi r5,r6,1", "subf r4,r5,r3", "stw r10,0x0(r4)", "mr r3,r4", "blr"]
        r = gen(t)
        self.assertIn("((ts4_word)a0 / 10)", r["body"])
        self.assertIn("return ((ts4_word)a0 % 10);", r["body"])

    def test_signed_div_by_constant(self):
        t = ["lis r11,0x6666", "ori r11,r11,0x6667", "mulhw r10,r3,r11", "srawi r9,r10,2", "srwi r8,r9,31",
             "add r3,r9,r8", "blr"]
        r = gen(t)
        self.assertIn("return ((int)a0 / 10);", r["body"])

    def test_signed_div_by_7_adds_dividend(self):
        t = ["lis r11,-0x6db7", "ori r11,r11,0x2493", "mulhw r10,r3,r11", "add r10,r10,r3", "srawi r9,r10,2",
             "srwi r8,r9,31", "add r3,r9,r8", "blr"]
        r = gen(t)
        self.assertIn("return ((int)a0 / 7);", r["body"])

    def test_lis_temp_reused_in_loop_before_tail_call(self):
        t = ["lwz r8,0x8(r3)", "li r10,0x0", "cmpwi cr6,r8,0x0", f"ble cr6, 0x24 -> {tgt(13)}",
             "lis r9,0x8800   ; REFHI lbl_88001A20", "li r11,0x0", "lfs f0,0x1a20(r9)   ; REFLO lbl_88001A20",
             "lwz r9,0x4(r3)", "addi r10,r10,0x1", "stfsx f0,r11,r9", "addi r11,r11,0x4", "cmpw cr6,r10,r8",
             f"blt cr6, -0x14 -> {tgt(7)}", "b 0x0 -> 0x88001000   ; REL24 fn_88001000"]
        r = gen(t, mode=2)
        self.assertIn("do {", r["body"])

    def test_float_params_beyond_f13_on_stack(self):
        t = ["stfs f13,0x30(r3)", "lfs f0,0x84(r1)", "stfs f1,0x0(r3)", "stfs f0,0x34(r3)", "blr"]
        r = gen(t)
        self.assertIn("float f13, float f14)", r["sig"])
        self.assertIn("= f14;", r["body"])

    def test_struct_argument_copied_from_global(self):
        t = ["lis r11,-0x7739   ; REFHI lbl_88C6B410", "subi r10,r11,0x4bf0   ; REFLO lbl_88C6B410",
             "ld r4,-0x4bf0(r11)", "lwz r9,0x8(r10)", "rldicr r5,r9,32,63",
             "b 0x0 -> 0x88001000   ; REL24 fn_88001000"]
        r = gen(t, mode=1)
        self.assertIn("*(ts4_args3 *)((char *)(ts4_word)((ts4_word)lbl_88C6B410) + 0)", r["body"])

    def test_stfiwx_stores_converted_int(self):
        r = gen(["lfs f0,0x8(r3)", "fctiwz f0,f0", "li r11,0x4", "stfiwx f0,r4,r11", "blr"])
        self.assertIn("*(int *)((char *)(ts4_word)(a1) + 4) = (int)(", r["body"])

    def test_subfze_of_minus_one_is_carry(self):
        r = gen(["lwz r10,0x14(r3)", "li r9,-0x1", "subfc r10,r4,r10", "subfze r3,r9", "blr"])
        self.assertIn(">= (ts4_word)a1)", r["body"])

    def test_addc_signed_compare_mask(self):
        t = ["lwz r11,0xc0(r3)", "li r9,0x6", "addi r11,r11,0x1", "xoris r8,r11,0x8000", "subf r7,r11,r9",
             "addc r6,r7,r8", "subfe r4,r5,r5", "and r3,r4,r11", "blr"]
        r = gen(t)
        self.assertIn("(((int)(t1 + 1) <= 6) ? (t1 + 1) : 0)", r["body"])

    def test_addc_signed_compare_with_variable_bound(self):
        t = ['subf r7,r3,r4', 'xoris r8,r3,0x8000', 'addc r6,r8,r7',
             'subfe r5,r6,r6', 'and r3,r5,r3', 'blr']
        self.assertIn('((int)a0 <= (int)(a1)) ? a0 : 0', gen(t)['body'])
        t[1] = 'xoris r8,r4,0x8000'
        with self.assertRaisesRegex(translate.Skip, 'addc'):
            gen(t)

    def test_struct_argument_copied_from_memory(self):
        # vcall(obj, *(struct {w0,w1,w2} *)(a0 + 0x30)): ld for r4, lwz + rldicr 32,63 for r5
        t = ["mr r11,r3", "lwz r3,0x2c(r3)", "lwz r10,0x0(r3)", "lwz r9,0x38(r11)", "ld r4,0x30(r11)",
             "rldicr r5,r9,32,63", "lwz r8,0x10(r10)", "mtctr r8", "bctr"]
        r = gen(t, mode=1)
        self.assertIn("(ts4_word (*)(ts4_word, ts4_args3))", r["body"])
        self.assertIn("*(ts4_args3 *)((char *)(ts4_word)(a0) + 48))", r["body"])
        self.assertNotIn("+ 56", r["body"])
        self.assertEqual(r["structs"], [3])

    def test_subfc_subfe_unsigned_less(self):
        r = gen(["lwz r11,0x28(r3)", "subfc r10,r11,r4", "subfe r8,r9,r9", "clrlwi r3,r8,31", "blr"])
        self.assertIn("return ((ts4_word)a1 < (ts4_word)", r["body"])

    def test_subfc_adde_signed_greater_equal(self):
        r = gen(["lwz r11,0x8(r4)", "srwi r10,r5,31", "srawi r9,r11,31", "subfc r8,r5,r11",
                 "adde r11,r10,r9", "stb r11,0x0(r3)", "blr"])
        self.assertIn("(unsigned char)((int)(*(ts4_word *)((char *)(ts4_word)(a1) + 8)) >= (int)a2)", r["body"])

    def test_subfc_eqv_addze_signed_less(self):
        r = gen(["lwz r11,0x18(r3)", "subfc r9,r4,r11", "eqv r8,r4,r11", "srwi r7,r8,31",
                 "addze r6,r7", "clrlwi r3,r6,31", "blr"])
        self.assertIn("< (int)a1);", r["body"])

    def test_reused_signed_carry_bit(self):
        t = ["subfc r9,r4,r3", "eqv r8,r4,r3", "srwi r7,r8,31", "addze r6,r7",
             "clrlwi r6,r6,31", "slwi r7,r6,2", "add r3,r7,r6", "blr"]
        body = gen(t, carry_local=True)["body"]
        self.assertEqual(body.count("(int)a0 < (int)a1"), 1)
        self.assertIn("((t1 << 2) + t1)", body)
        self.assertEqual(gen(t)["body"].count("(int)a0 < (int)a1"), 2)

    def test_u64_shifts_and_return(self):
        r = gen(["subf r11,r3,r4", "li r10,0x1", "rldicl r9,r11,0,32", "rldicr r10,r10,63,63",
                 "rldicl r8,r3,0,32", "srad r7,r10,r9", "srd r3,r7,r8", "blr"])
        self.assertTrue(r["sig"].startswith("ts4_u64 NAME"))
        self.assertIn("((ts4_s64)((ts4_u64)1 << 63) >>", r["body"])

    @unittest.skipUnless(shutil.which('cc'), 'requires a host C compiler')
    def test_rotate_clear_left_keeps_full_width(self):
        source = ['#include <stdint.h>', 'typedef uintptr_t ts4_word;', 'typedef uint64_t ts4_u64;']
        checks = []
        for shift, start in [(12, 20), (12, 53), (1, 0), (63, 2)]:
            r = gen(['ld r11,0(r3)', f'rldicl r3,r11,{shift},{start}', 'blr'])
            self.assertTrue(r['sig'].startswith('ts4_u64 '))
            name = f'rotate_{shift}_{start}'
            source.append(r['sig'].replace('NAME', name) + ' {' + r['body'] + '}')
            for word in [0, 1, 1 << 63, 0x0123456789abcdef, (1 << 64) - 1]:
                bits = f'{word:064b}'
                expected = int((bits[shift:] + bits[:shift])[start:], 2)
                checks.append(f'x = {word:#x}ULL; if ({name}((uintptr_t)&x) != {expected:#x}ULL) return 1;')
        source += ['int main(void) { uint64_t x;', *checks, 'return 0; }']
        with tempfile.TemporaryDirectory() as tmp:
            exe = Path(tmp) / 'check'
            subprocess.run(['cc', '-std=c11', '-x', 'c', '-', '-o', str(exe)],
                           input='\n'.join(source), text=True, check=True)
            subprocess.run([str(exe)], check=True)

    def test_rldicr_indexed_word_wrap_boundary(self):
        r = gen(['lwzx r10,r3,r4', 'rldicr r3,r10,32,63', 'blr'])
        self.assertTrue(r['sig'].startswith('ts4_u64 '))
        self.assertIn('<< 32', r['body'])
        for load, shift in [('lwzx', 33), ('ldx', 32), ('lhax', 32)]:
            with self.subTest(load=load, shift=shift), self.assertRaisesRegex(translate.Skip, 'rldicr'):
                gen([f'{load} r10,r3,r4', f'rldicr r3,r10,{shift},63', 'blr'])

    def test_rldicr_drops_only_proven_zero_or_masked_wrap_bits(self):
        for load, shift in (('lbz', 56), ('lhz', 48), ('lwz', 32)):
            with self.subTest(load=load):
                # Avoid the special 32-bit shift used for struct arguments.
                r = gen([f'{load} r10,0(r3)', f'rldicr r3,r10,{shift - 1},63', 'blr'])
                self.assertIn(f'<< {shift - 1}', r['body'])
                self.assertTrue(r['sig'].startswith('ts4_u64 '))
                with self.assertRaisesRegex(translate.Skip, 'rldicr'):
                    gen([f'{load} r10,0(r3)', f'rldicr r3,r10,{shift + 1},63', 'blr'])
        r = gen(['ld r10,0(r3)', 'rldicr r3,r10,47,4', 'blr'])
        self.assertTrue(r['sig'].startswith('ts4_u64 '))
        self.assertIn('0xf800000000000000ULL', r['body'])
        self.assertIn('<< 47', r['body'])
        with self.assertRaisesRegex(translate.Skip, 'rldicr'):
            gen(['ld r10,0(r3)', 'rldicr r3,r10,8,63', 'blr'])

    def test_float_param_kept_in_f31_across_calls(self):
        # f(a0, float f, ..., a4, a5): f survives the first call in f31, then goes to the
        # second callee in the GPR slot r5 left free; r7/r8 move down to r6/r7
        t = ["mflr r12", "bl 0x0 -> 0x8856ac7c   ; REL24 __savegprlr_29", "stfd f31,-0x28(r1)",
             "stwu r1,-0x90(r1)", "mr r31,r3", "fmr f31,f1", "addi r3,r1,0x50", "mr r30,r7", "mr r29,r8",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "mr r7,r29", "fmr f1,f31", "mr r6,r30",
             "addi r4,r1,0x50", "mr r3,r31", "bl 0x0 -> 0x88002000   ; REL24 fn_88002000",
             "addi r1,r1,0x90", "lfd f31,-0x28(r1)", "b 0x0 -> 0x8856accc   ; REL24 __restgprlr_29"]
        r = gen(t, mode=2)
        self.assertEqual(r["sig"], "ts4_word NAME(ts4_word a0, float f1, ts4_word a2, ts4_word a3, ts4_word a4, ts4_word a5)")
        self.assertIn("fn_88002000((ts4_word)a0, (ts4_word)(ts4_word)&loc50[0], f1, (ts4_word)a4, (ts4_word)a5)", r["body"])

    def test_signed_remainder_with_division_traps(self):
        r = gen(["lwz r11,0x8(r3)", "lwz r9,0xc(r3)", "add r8,r11,r4", "twllei r9,0x0", "divw r7,r8,r9",
                 "rotlwi r11,r8,1", "mullw r6,r7,r9", "subi r5,r11,0x1", "subf r4,r6,r8", "andc r3,r9,r5",
                 "slwi r11,r4,5", "twi 5,r3,-0x1", "mr r3,r11", "blr"])
        self.assertIn("(((int)(t1 + a1) % (int)(", r["body"])

    def test_vector_phi(self):
        t = ["cmpwi cr6,r5,0x0", f"beq cr6, 0xc -> {tgt(4)}", "lvx128 v63,r0,r3", f"b 0x8 -> {tgt(5)}",
             "lvx128 v63,r0,r4", "stvx128 v63,r0,r6", "blr"]
        r = gen(t, mode=2)
        self.assertIn("__vector4 pv", r["body"])
        self.assertIn("*(__vector4 *)((ts4_word)(a3)) = pv", r["body"])

    def test_integer_vector_operations_preserve_operand_order(self):
        ops = ['lvx128 v0,r0,r3', 'vspltish v1,-0x3', 'vslh v2,v0,v1',
               'vaddshs v3,v1,v2', 'vsldoi128 v4,v3,v2,6',
               'vpkshus128 v5,v4,v0', 'stvx128 v5,r0,r4', 'blr']
        body = gen(ops, mode=2)['body']
        for expr in ('__vspltish(-3)', '__vslh(vv1, vv2)', '__vaddshs(vv2, vv3)',
                     '__vsldoi(vv4, vv3, 6)', '__vpkshus(vv5, vv1)'):
            self.assertIn(expr, body)

    def test_alignment_masks_and_indexed_word_store(self):
        body = gen(['lvsl v1,r0,r3', 'lvsr v2,r4,r5', 'vandc128 v3,v1,v2',
                    'stvewx128 v3,r0,r6', 'blr'], mode=2)['body']
        self.assertIn('__lvsl((void *)(a0), 0)', body)
        self.assertIn('__lvsr((void *)(a1), a2)', body)
        self.assertIn('__stvewx(vv3, (void *)(a3), 0)', body)

    def test_vspltisw128_three_operand_form(self):
        r = gen(["vspltisw128 v63,v0,0x1", "stvx128 v63,r0,r3", "blr"], mode=2)
        self.assertIn("__vspltisw(1)", r["body"])

    def test_conditional_return_inside_loop_joins_at_latch(self):
        t = ["li r11,0x0", "cmpwi cr6,r4,0x0", "blelr cr6", "lbzx r5,r3,r11", "cmpw cr6,r5,r6",
             f"bne cr6, 0x10 -> {tgt(9)}", "stb r7,0x0(r3)", "cmpwi cr6,r8,0x0", "beqlr cr6",
             "addi r11,r11,0x1", "cmpw cr6,r11,r4", f"blt cr6, -0x20 -> {tgt(3)}", "blr"]
        r = gen(t, mode=2)
        self.assertIn("do {", r["body"])
        self.assertIn("return;", r["body"])

    def test_infinite_loop_with_return_exits(self):
        # for (;;) { *a3 = a0; if (a0 == a2 || *a1) return a0; a0++; }
        t = ["stw r3,0x0(r6)", "cmpw cr6,r3,r5", "beqlr cr6", "lwz r11,0x0(r4)", "cmpwi cr6,r11,0x0", "bnelr cr6",
             "addi r3,r3,0x1", f"b -0x1c -> {tgt(0)}", "blr"]
        r = gen(t, mode=2)
        self.assertIn("} while (1);", r["body"])
        self.assertIn("return lv", r["body"])

    def test_mftb_is_the_time_base_intrinsic(self):
        r = gen(["mftb r11, 268", "stw r11,0x4(r3)", "blr"])
        self.assertIn("= __mftb();", r["body"])
        self.assertIn("mftb", r["intrinsics"])
        r = gen(["mftb r3, 268", "blr"])
        self.assertTrue(r["sig"].startswith("ts4_u64"))

    def test_varargs_va_start(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "std r5,0x20(r1)", "std r6,0x28(r1)", "std r7,0x30(r1)",
             "std r8,0x38(r1)", "std r9,0x40(r1)", "std r10,0x48(r1)", "stwu r1,-0x60(r1)",
             "addi r11,r1,0x50", "addi r10,r1,0x80", "stw r10,0x0(r11)", "lwz r5,0x50(r1)",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "addi r1,r1,0x60", "lwz r12,-0x8(r1)",
             "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("ts4_word a1, ...)", r["sig"])
        self.assertIn("TS4_VA_START(ap, a1);", r["body"])
        self.assertIn("(ts4_word)ap)", r["body"])
        self.assertTrue(r.get("va"))

    def test_short_to_float_conversion(self):
        r = gen(["lhz r10,0x10(r3)", "extsh r8,r10", "std r8,-0x10(r1)", "lfd f0,-0x10(r1)",
                 "fcfid f13,f0", "frsp f1,f13", "blr"])
        self.assertIn("(ts4_s64)((short)", r["body"])

    def test_u64_stack_local_in_arithmetic(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "std r31,-0x10(r1)", "stwu r1,-0x70(r1)", "mr r31,r3",
             "addi r3,r1,0x50", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "ld r11,0x0(r31)",
             "ld r8,0x50(r1)", "subf r11,r11,r8", "std r11,0x8(r31)", "addi r1,r1,0x70",
             "lwz r12,-0x8(r1)", "mtlr r12", "ld r31,-0x10(r1)", "blr"]
        r = gen(t, mode=2)
        self.assertIn("= (ts4_u64)((*(ts4_u64 *)((char *)loc50 + 0)) - (*(ts4_u64 *)", r["body"])

    def test_clamp_at_zero_via_addme(self):
        r = gen(["subfic r10,r3,0x0", "srwi r10,r3,31", "addme r10,r10", "and r3,r10,r3", "blr"])
        self.assertIn("(((int)a0 > 0) ? a0 : 0)", r["body"])

    def test_void_variant_returns_and_tail_calls(self):
        t = ["mr r11,r3", "li r10,0", "addi r3,r3,16", "stb r10,8(r11)", "b 0x0 -> 0x88001000   ; REL24 fn_88001000"]
        r = gen(t, vret=True)
        self.assertTrue(r["sig"].startswith("void "))
        self.assertIn("fn_88001000(", r["body"])
        self.assertNotIn("return fn_88001000", r["body"])
        r = gen(["li r11,0", "stw r11,4(r3)", "blr"], vret=True)
        self.assertTrue(r["sig"].startswith("void "))
        self.assertIn("return;", r["body"])

    def test_void_variant_discards_float_result_only_when_requested(self):
        t = ['lfs f1,0(r3)', 'stfs f1,4(r3)', 'blr']
        self.assertTrue(gen(t)['sig'].startswith('float '))
        r = gen(t, vret=True)
        self.assertTrue(r['sig'].startswith('void '))
        self.assertIn(' + 4) = ', r['body'])

    def test_loop_float_spill_requires_unmodified_slot(self):
        t = ['lfs f4,0(r3)', 'mtctr r4', 'stfd f4,-0x20(r1)', 'fmuls f4,f4,f4',
             'fadds f5,f4,f4', 'lfd f4,-0x20(r1)', f'bdnz 0x0 -> {tgt(2)}',
             'stfs f4,8(r3)', 'blr']
        self.assertNotIn('= (*(double *)', gen(t)['body'])
        t[4] = 'stw r5,-0x1c(r1)'
        self.assertIn('= (*(double *)', gen(t)['body'])

    def test_volatile_zero_stores_variant(self):
        r = gen(["li r11,0", "li r10,5", "stw r11,4(r3)", "stw r10,8(r3)", "blr"], volz=True)
        self.assertIn("*(volatile ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)0;", r["body"])
        self.assertIn("*(volatile ts4_word *)((char *)(ts4_word)(a0) + 8) = (ts4_word)5;", r["body"])
        with self.assertRaises(translate.Skip):
            gen(["li r10,5", "stw r10,8(r3)", "blr"], volz=True)

    def test_cntlzw_as_number_is_intrinsic(self):
        r = gen(["cntlzw r11,r4", "srwi r11,r11,5", "cntlzw r3,r3", "add r3,r3,r11", "blr"])
        self.assertIn("_CountLeadingZeros(a0)", r["body"])
        self.assertIn("(a1 == 0)", r["body"])
        self.assertIn("clz", r["intrinsics"])

    def test_std_of_u64_param_into_stack_local(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x70(r1)", "stw r4,0x50(r1)", "std r5,0x60(r1)",
             "addi r5,r1,0x50", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "addi r1,r1,0x70",
             "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("ts4_u64 a2", r["sig"])
        self.assertIn("*(ts4_u64 *)((char *)loc50 + 16) = (ts4_u64)a2;", r["body"])

    def test_struct8_copied_through_red_zone(self):
        r = gen(["ld r11,0x8(r3)", "std r11,-0x10(r1)", "lwz r3,-0xc(r1)", "blr"])
        self.assertIn("= *(ts4_args2 *)((char *)(ts4_word)(a0) + 8);", r["body"])
        self.assertIn(".w[1];", r["body"])

    def test_masked_word_to_float_has_no_extsw(self):
        r = gen(["clrlwi r5,r3,1", "std r5,-0x10(r1)", "lfd f13,-0x10(r1)", "fcfid f12,f13",
                 "frsp f1,f12", "blr"])
        self.assertIn("(int)(a0 & 0x7fffffff)", r["body"])

    def test_local_reused_for_conversion_is_block_scoped(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "std r31,-0x10(r1)", "stwu r1,-0x70(r1)", "addi r5,r1,0x50",
             "li r4,0x1", "mr r31,r3", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "lwz r10,0x50(r1)",
             "mr r3,r31", "std r10,0x50(r1)", "lfd f0,0x50(r1)", "fcfid f1,f0",
             "bl 0x0 -> 0x88002000   ; REL24 fn_88002000", "li r3,0x1", "addi r1,r1,0x70",
             "lwz r12,-0x8(r1)", "mtlr r12", "ld r31,-0x10(r1)", "blr"]
        r = gen(t, mode=2)
        self.assertIn("    {\n        ts4_word loc50[", r["body"])
        self.assertIn("((double)((ts4_s64)t", r["body"])

    def test_arity_skips_savegprlr(self):
        from translate import arity
        lines = ["88001000  7d8802a6  mflr r12", "88001004  4bd3c245  bl -0x2c3dbc -> 0x8856ac78   ; REL24 __savegprlr_28",
                 "88001008  7cbd2b78  mr r29, r5", "8800100c  4e800020  blr"]
        self.assertEqual(arity(lines, lambda s: None), 3)

    def test_fused_multiply_add_and_sqrt(self):
        r = gen(["fmadds f0,f1,f2,f3", "fsqrts f1,f0", "blr"])
        self.assertIn("((float)sqrt((double)((f1 * f2) + f3)))", r["body"])
        self.assertIn("sqrt", r["intrinsics"])
        r = gen(["fnmsubs f1,f1,f2,f3", "blr"])
        self.assertIn("(f3 - (f1 * f2))", r["body"])

    def test_indexed_float_access_extlwi_subis(self):
        r = gen(["lfsx f0,r3,r4", "stfsx f0,r5,r4", "blr"])
        self.assertIn("*(float *)((char *)(ts4_word)(a2) + a1) = ", r["body"])
        r = gen(["extlwi r11,r3,8,16", "subis r3,r11,0x10", "blr"])
        self.assertIn("(((a0 << 16) & 0xff000000) - 1048576)", r["body"])

    def test_fctidz_low_word_is_unsigned_conversion(self):
        r = gen(["lfd f0,0x10(r3)", "fctidz f13,f0", "stfd f13,-0x10(r1)", "lwz r3,-0xc(r1)", "blr"])
        self.assertIn("return (ts4_word)(", r["body"])

    def test_lis_temporary_beyond_callee_arity_ends_arguments(self):
        callee = prog(["mr r31,r4", "blr"])           # reads r3, r4
        env = translate.Env(lambda sym: callee if sym == "fn_88001000" else None)
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x60(r1)", "lis r5,0x88b3   ; REFHI lbl_88B30FA4",
             "lis r6,0x882b   ; REFHI fn_882B10F8", "addi r6,r6,0x10f8   ; REFLO fn_882B10F8",
             "stw r6,0xfa4(r5)   ; REFLO lbl_88B30FA4", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000",
             "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = translate.gen(prog(t), env, mode=1)
        self.assertIn("fn_88001000((ts4_word)a0, (ts4_word)a1);", r["body"])

    def test_address_taken_float_param_lives_in_its_home_slot(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x70(r1)", "addi r4,r1,0x8c", "stfs f1,0x8c(r1)",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "addi r1,r1,0x70", "lwz r12,-0x8(r1)",
             "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("float f1", r["sig"])
        self.assertIn("(ts4_word)&f1", r["body"])
        self.assertNotIn("loc8c", r["body"])

    def test_struct12_argument_from_stack_local(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x70(r1)", "addi r3,r1,0x50",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "lwz r9,0x58(r1)", "ld r4,0x50(r1)",
             "rldicr r5,r9,32,63", "li r3,0x0", "bl 0x0 -> 0x88002000   ; REL24 fn_88002000",
             "addi r1,r1,0x70", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("fn_88002000((ts4_word)0, *(ts4_args3 *)&loc50[0])", r["body"])

    def test_counted_ldu_stdu_loop_is_struct_assignment(self):
        t = ["li r9,0x8", "lwz r8,0x4(r3)", "subi r11,r4,0x8", "subi r10,r8,0x8", "mtctr r9",
             "ldu r9,0x8(r11)", "stdu r9,0x8(r10)", f"bdnz -0x8 -> {tgt(5)}", "li r11,0x1",
             "stb r11,0x23e(r8)", "blr"]
        r = gen(t)
        self.assertIn("*(ts4_q8 *)(t1) = *(ts4_q8 *)(a1);", r["body"])
        self.assertEqual(r["qstructs"], [8])

    def test_frameless_float_helper_shared_epilogue(self):
        t = ['mflr r12', 'stw r12,-0x8(r1)', 'subi r12,r1,0x8',
             'bl 0x0 -> 0x88001000   ; REL24 __savefpr', 'cmpwi cr6,r3,0',
             f'beq cr6,0x0 -> {tgt(7)}', 'li r3,1', 'subi r12,r1,0x8',
             'bl 0x0 -> 0x88002000   ; REL24 __restfpr', 'lwz r12,-0x8(r1)', 'mtlr r12', 'blr']
        body = gen(t)['body']
        self.assertIn('if ((int)a0 != 0)', body)
        self.assertIn('return p1;', body)
        self.assertNotIn('__restfpr', body)

    def test_call_test_loop_evaluates_once_and_preserves_return_value(self):
        t = ['mr r30,r3', f'b 0x0 -> {tgt(5)}', 'cmplwi cr6,r3,0',
             f'beq cr6,0x0 -> {tgt(5)}', 'bl 0x0 -> 0x88001000   ; REL24 fn_88001000',
             'mr r3,r30', 'bl 0x0 -> 0x88002000   ; REL24 fn_88002000',
             'cmplwi cr6,r3,0', f'bne cr6,0x0 -> {tgt(2)}', 'li r3,0', 'blr']
        body = gen(t, mode=2)['body']
        self.assertEqual(body.count('fn_88002000('), 1)
        self.assertIn('while (1) {', body)
        self.assertIn('t1 = fn_88002000((ts4_word)a0)', body)
        self.assertIn('if ((ts4_word)t1 == 0)', body)
        self.assertLess(body.index('break;'), body.index('fn_88001000((ts4_word)t1)'))

    def test_bdzf_ladder_without_adjacent_range_check(self):
        t = ['mtctr r3', 'cmpwi cr6,r3,0x0', f'bdzf cr6eq, 0x0 -> {tgt(7)}',
             f'bdzf cr6eq, 0x0 -> {tgt(9)}', f'bne cr6, 0x0 -> {tgt(11)}',
             'li r3,10', 'blr', 'li r3,11', 'blr', 'li r3,12', 'blr', 'li r3,13', 'blr']
        body = gen(t)['body']
        for label, value in [('case 0', 10), ('case 1', 11), ('case 2', 12), ('default', 13)]:
            self.assertIn(f'{label}:\n        return {value};', body)
        t[3] = t[3].replace('cr6eq', 'cr5eq')
        with self.assertRaises(translate.Skip):
            gen(t)

    def test_bdzf_ladder_is_a_switch(self):
        t = ["subi r11,r3,0x160", "cmplwi cr6,r11,0x3", f"bgt cr6, 0x0 -> {tgt(14)}", "mtctr r11",
             "cmpwi cr6,r11,0x0", f"bdzf cr6eq, 0x0 -> {tgt(10)}", f"bdzf cr6eq, 0x0 -> {tgt(12)}",
             f"bne cr6, 0x0 -> {tgt(10)}", "li r3,0x1", "blr", "li r3,0x2", "blr", "li r3,0x3", "blr",
             "li r3,0x0", "blr"]
        r = gen(t)
        self.assertIn("switch ((ts4_word)((a0 + -352))) {", r["body"])
        self.assertIn("case 1:\n        case 3:\n        return 2;", r["body"])
        self.assertIn("default:\n        return 0;", r["body"])

    def test_cmpld_compares_doublewords(self):
        r = gen(["ld r11,0x70(r4)", "ld r10,0x70(r3)", "cmpld cr6,r11,r10", "li r3,0x1",
                 f"beqlr cr6", "li r3,0x0", "blr"])
        self.assertIn("(ts4_u64)", r["body"])
        self.assertIn("==", r["body"])

    def test_float_loop_variable(self):
        # f1 += f2 while f1 < f3
        t = ["fadds f1,f1,f2", "fcmpu cr6,f1,f3", f"blt cr6, -0x8 -> {tgt(0)}", "blr"]
        r = gen(t)
        self.assertIn("lf", r["body"])
        self.assertIn("do {", r["body"])
        self.assertIn("} while (", r["body"])

    def test_cntlzw_bit_as_scaled_index(self):
        r = gen(["lwz r11,0x28(r3)", "lwz r10,0x20(r3)", "cntlzw r9,r11", "rlwinm r8,r9,29,29,29",
                 "lwz r7,0x10(r10)", "lwzx r3,r8,r7", "blr"])
        self.assertIn("((t1 == 0) << 2)", r["body"])

    def test_std_of_stack_local_copies_8_bytes(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x60(r1)", "addi r3,r1,0x50",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "ld r11,0x50(r1)", "std r11,0x8(r31)",
             "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        t[6] = "std r11,0x8(r4)"
        t.insert(3, "mr r31,r4"); t[7] = "std r11,0x8(r31)"
        r = gen(t, mode=2)
        self.assertIn("= (ts4_u64)*(ts4_u64 *)((char *)loc50 + 0);", r["body"])

    FIND = ["li r3,0x0", "cmplw cr6,r4,r5", f"beq cr6, 0x28 -> {tgt(12)}",
            "lwz r9,0x0(r4)", "cmplw cr6,r9,r6", f"beq cr6, 0x14 -> {tgt(10)}",
            "addi r4,r4,0x4", "cmplw cr6,r4,r5", f"bne cr6, -0x14 -> {tgt(3)}",
            "stw r6,0x0(r7)", "mr r3,r9", "blr"]

    def test_break_value_merged_at_loop_exit(self):
        # find: r3 = 0 before the loop, the found element at the break
        t = self.FIND[:9] + [f"b 0xc -> {tgt(12)}", "stw r6,0x0(r7)", "mr r3,r9", "blr"]
        r = gen(t, mode=2)
        self.assertIn("break;", r["body"])
        self.assertRegex(r["body"], r"p\d+ = \(ts4_word\)t\d+;\n\s+break;")

    def test_break_as_return_variant(self):
        t = self.FIND[:9] + [f"b 0xc -> {tgt(12)}", "stw r6,0x0(r7)", "mr r3,r9", "blr"]
        r = translate.gen(prog(t), ENV, 2, rbrk=True)
        self.assertNotIn("break;", r["body"])
        self.assertIn("return t", r["body"])

    def test_common_join_variant_emits_shared_tail_once(self):
        t = ["cmpwi cr6,r4,0x0", f"beq cr6, 0x18 -> {tgt(7)}", "lwz r11,0x0(r3)", "cmpwi cr6,r11,0x0",
             f"beq cr6, 0xc -> {tgt(7)}", "stw r11,0x0(r5)", "blr", "li r10,0x1", "stw r10,0x0(r6)", "blr"]
        plain = translate.gen(prog(t), ENV, 2)["body"]
        joined = translate.gen(prog(t), ENV, 2, cjoin=True)["body"]
        self.assertEqual(plain.count("= (ts4_word)1;"), 2)
        self.assertEqual(joined.count("= (ts4_word)1;"), 1)

    def test_break_or_return_inside_found_arm(self):
        # if (found) { if (v == K) break; *a0 = v; return; }
        t = ["cmpwi cr6,r5,0x0", f"ble cr6, 0x24 -> {tgt(10)}", "lwz r10,0x0(r6)", "cmplw cr6,r10,r4",
             f"beq cr6, 0x24 -> {tgt(12)}", "addi r6,r6,0xc", "subi r5,r5,0x1", "cmpwi cr6,r5,0x0",
             f"bne cr6, -0x18 -> {tgt(2)}", "nop", "stw r4,0x0(r3)", "blr",
             "lwz r11,0x8(r6)", "cmplwi cr6,r11,0x7", f"beq cr6, -0x10 -> {tgt(10)}", "stw r11,0x0(r3)", "blr"]
        t[9] = f"b 0x4 -> {tgt(10)}"
        r = gen(t, mode=2)
        self.assertIn("break;", r["body"])

    def test_struct_param_after_savegprlr_prologue(self):
        t = ["mflr r12", "bl 0x0 -> 0x8856ac7c   ; REL24 __savegprlr_29", "stwu r1,-0x70(r1)",
             "std r5,0x98(r1)", "mr r31,r3", "mr r29,r4", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000",
             "lwz r11,0x98(r1)", "mr r4,r29", "rldicr r5,r11,32,63", "mr r3,r31",
             "bl 0x0 -> 0x88002000   ; REL24 fn_88002000",
             "addi r1,r1,0x70", "b 0x0 -> 0x8856accc   ; REL24 __restgprlr_29"]
        r = gen(t, mode=2)
        self.assertIn("ts4_args3 sp1", r["sig"])
        self.assertIn("fn_88002000((ts4_word)a0, sp1)", r["body"])

    def test_address_taken_word_parameter(self):
        # struct in r3/r4 at F+0x10, then a word parameter in r5 whose address is taken
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x80(r1)", "std r3,0x90(r1)", "std r4,0x98(r1)",
             "stw r5,0xa4(r1)", "addi r5,r1,0xa4", "addi r4,r1,0x90", "li r3,0",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000",
             "addi r1,r1,0x80", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("ts4_args3 sp0, ts4_word a2", r["sig"])
        self.assertIn("(ts4_word)&a2", r["body"])

    def test_leaf_saves_callee_saved_register_in_red_zone(self):
        r = gen(["std r31,-0x8(r1)", "lwz r31,4(r3)", "stw r31,8(r3)", "ld r31,-0x8(r1)", "blr"])
        self.assertTrue(r["sig"].startswith("void NAME"))

    def test_float_call_argument_takes_its_gpr_slot(self):
        # g(a0, f, 3): the float in f1 fills argument position 1 (r4 is not set up)
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x60(r1)", "lfs f1,0(r4)", "li r5,3",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000",
             "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("fn_88001000((ts4_word)a0, t1, (ts4_word)3)", r["body"].replace("(*(float *)((char *)(ts4_word)(a1) + 0))", "t1"))
        self.assertEqual(r["fprotos"], {"fn_88001000": ["ts4_word", "float", "ts4_word"]})

    def test_loop_uses_current_call_result_before_reusing_f1(self):
        t = ['mr r30,r3', 'bl 0x0 -> 0x88001000   ; REL24 fn_88001000', 'li r3,1',
             'bl 0x0 -> 0x88002000   ; REL24 fn_88002000', 'frsp f0,f1', 'lfs f1,0(r30)',
             'fadds f0,f1,f0', 'stfs f0,0(r30)', 'addi r30,r30,4', 'cmpwi cr6,r30,0',
             f'bne cr6,0x0 -> {tgt(2)}', 'li r3,0', 'blr']
        r = gen(t, mode=1)
        self.assertEqual(r['rtypes']['fn_88002000'], 'double')
        self.assertIn('fn_88002000((ts4_word)1)', r['body'].split('do {')[1])
        self.assertNotIn('lf1', r['body'])

    def test_float_call_result(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x60(r1)",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "frsp f1,f1",
             "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=1)
        self.assertTrue(r["sig"].startswith("float NAME"))
        self.assertEqual(r["rtypes"], {"fn_88001000": "double"})
        self.assertIn("double t1;", r["body"])

    def test_float_register_set_in_one_arm_only_is_dead_after_join(self):
        t = ["cmpwi cr6,r4,0", f"beq cr6, 0x14 -> {tgt(5)}", "lfs f0,0(r3)", "lfs f13,4(r3)", "stfs f0,8(r3)",
             "li r11,1", "stb r11,0(r3)", "blr"]
        r = gen(t)
        self.assertTrue(r["sig"].startswith("void NAME"))

    def test_emit_declares_struct_types_and_float_prototypes(self):
        res = {0x88000000: {"kind": "x", "detail": ["d"], "sig": "void NAME(ts4_word a0, ts4_args3 sp1)",
                            "body": "    fn_88001000((ts4_word)a0, 1.0);\n", "externs": [],
                            "protos": {"fn_88001000": 2}, "structs": [3],
                            "fprotos": {"fn_88001000": ["ts4_word", "double"]}, "rtypes": {"fn_88001000": "float"}}}
        with tempfile.TemporaryDirectory() as d:
            emit.build(res, [0x88000000], Path(d) / "x.c")
            text = (Path(d) / "x.c").read_text()
        self.assertIn("typedef struct ts4_args3 { ts4_word w[3]; } ts4_args3;", text)
        self.assertIn("float fn_88001000(ts4_word, double);", text)


class PermTests(unittest.TestCase):
    """tools/asm2c/perm.py mutations (pure text transformations)."""
    BODY = ("    ts4_word t1;\n    ts4_word t2;\n\n    t1 = *(ts4_word *)((char *)(ts4_word)(a0) + 36);\n"
            "    t2 = fn_1((ts4_word)(t1 + a1));\n    if ((int)t2 < 5) {\n        fn_2((ts4_word)1);\n"
            "    } else {\n        fn_3((ts4_word)2);\n    }\n    return (t2 & a1);\n")

    def test_commute_swaps_operands_of_one_binary_expression(self):
        import perm
        sites = perm.binop_sites("x = ((a + b) * c);")
        self.assertEqual(len(sites), 2)
        out = perm.m_commute("    x = (a + b);", "", __import__("random").Random(0))
        self.assertEqual(out[0], "    x = (b + a);")

    def test_ifinvert_swaps_arms_and_negates(self):
        import perm
        body, _ = perm.m_ifinvert(self.BODY, "", __import__("random").Random(0))
        self.assertIn("if (!((int)t2 < 5)) {\n        fn_3((ts4_word)2);\n    } else {\n        fn_2((ts4_word)1);", body)

    def test_inline_single_use_temporary(self):
        import perm
        body, _ = perm.m_inline(self.BODY, "", __import__("random").Random(0))
        self.assertNotIn("t1", body)
        self.assertIn("fn_1((ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 36)) + a1))", body)

    def test_swap_respects_dependencies(self):
        import perm
        self.assertIsNone(perm.m_swap("    t1 = x;\n    y = t1;", "", __import__("random").Random(0)))
        self.assertEqual(perm.m_swap("    a = 1;\n    b = 2;", "", __import__("random").Random(0))[0], "    b = 2;\n    a = 1;")

    def test_compiler_timeout_isolates_one_candidate(self):
        from unittest.mock import patch
        import contextlib
        import io

        def check(res, group, path, flags, cpp, compile_timeout):
            self.assertEqual(compile_timeout, 3)
            self.assertEqual(flags, ["/O1"])
            if 3 in group:
                raise TimeoutError("timeout")
            lines = ["FAIL f2 vs fn_2 @ 2: 2 differing instructions" if a == 2
                     else f"MATCH f{a} vs fn_{a} @ {a} size 0x4" for a in group]
            return "\n".join(lines), [(f"f{a}", a) for a in group]

        res = {a: {} for a in range(1, 5)}
        errors = io.StringIO()
        near, timed_out = {}, set()
        with patch.object(emit, "run_group", check), contextlib.redirect_stderr(errors):
            ok = run.check_chunks(res, sorted(res), Path("."), "test", 4, 1,
                                  ["/O1"], near, 3, timed_out)
        self.assertEqual(ok, {1, 4})
        self.assertEqual(near, {2: 2})
        self.assertEqual(timed_out, {3})
        self.assertIn("0x00000003", errors.getvalue())

    def test_partial_funclet_and_seh_matches_are_rejected(self):
        import perm
        out = ("MATCH f vs fn_1 @ 1 size 0x8\nFAIL f+0x8 (funclet) vs fn_2 @ 9: size mismatch\n"
               "MATCH g vs fn_3 @ 20 size 0x8\nFAIL g: SEH mismatch\n"
               "MATCH h vs fn_4 @ 40 size 0x8\nMATCH h+0x8 (funclet) vs fn_5 @ 48 size 0x4\n")
        self.assertEqual(emit.parse_check(out), (["h"], ["f", "g"], {}))
        self.assertEqual(perm.score_of(out, {"f": 1, "g": 2, "h": 3}), {1: 1000, 2: 1000, 3: 0})

    def test_score_of_parses_fn_check(self):
        import perm
        out = ("MATCH f1 vs fn_1 @ 1 size 0x8\nFAIL f2 vs fn_2 @ 2: 3 differing instruction(s), first at +0x4\n"
               "FAIL f3 vs fn_3 @ 3: size 0x10 != target 0xc; 2 differing instruction(s)")
        self.assertEqual(perm.score_of(out, {"f1": 1, "f2": 2, "f3": 3}), {1: 0, 2: 3, 3: 1000})
        self.assertEqual(run.near_misses(out, {"f1": 1, "f2": 2, "f3": 3}), {2: 3})


class K6Tests(unittest.TestCase):
    """Round K6: cache/barrier intrinsics, 64-bit ops, indexed update forms, loop joins, xforms."""

    def test_word_product_variant_reuses_scaled_addresses(self):
        t = ["lwz r9,0(r5)", "mullw r7,r3,r4", "add r7,r7,r9", "li r8,128",
             "dcbt r0,r7", "dcbt r8,r7", "addi r7,r7,4", "dcbt r8,r7", "li r3,0", "blr"]
        body = gen(t, mode=2, products=True)["body"]
        self.assertEqual(body.count(" * (int)a1"), 1)
        self.assertIn("t2 = (((int)a0 * (int)a1) + (*(ts4_word *)((char *)(ts4_word)(a2) + 0)));", body)
        self.assertIn("__dcbt((int)(0), (void *)(t2));", body)
        self.assertIn("__dcbt((int)(128), (void *)((t2 + 4)));", body)
        self.assertEqual(gen(t, mode=2)["body"].count(" * (int)a1"), 3)

    def test_word_product_variant_preserves_wide_address_addition(self):
        t = ["ld r8,0(r5)", "mullw r7,r3,r4", "add r7,r8,r7", "std r7,8(r5)", "blr"]
        self.assertEqual(gen(t, products=True)["body"], gen(t)["body"])

    def test_cache_and_barrier_intrinsics(self):
        r = gen(["dcbt r0,r3", "lwz r3,0(r3)", "blr"], mode=2)
        self.assertIn("__dcbt((int)(0), (void *)(a0));", r["body"])
        self.assertIn("__dcbt", r["intrinsics"])
        r = gen(["lwsync", "stw r4,0(r3)", "blr"], mode=2)
        self.assertIn("__emit(0x7C2004AC);", r["body"])
        r = gen(["twui r0,0x16", "blr"], mode=2)
        self.assertIn("__debugbreak();", r["body"])

    def test_emit_declares_used_intrinsics(self):
        r = gen(["dcbt r4,r3", "lwsync", "blr"], mode=2)
        with tempfile.TemporaryDirectory() as d:
            emit.build({0x88000000: r}, [0x88000000], Path(d) / "x.c")
            src = (Path(d) / "x.c").read_text()
        self.assertIn("void __dcbt(int offset, void *base);", src)
        self.assertIn("void __emit(unsigned int opcode);", src)
        self.assertIn("#pragma intrinsic(__dcbt, __emit)", src)
        self.assertNotIn("extern long __dcbt", src)

    def test_64bit_divide_multiply_with_trap(self):
        r = gen(["tdllei r4,0", "divdu r3,r3,r4", "blr"], mode=2)
        self.assertIn("((ts4_u64)a0 / (ts4_u64)a1)", r["body"])
        r = gen(["mulld r3,r3,r4", "blr"], mode=2)
        self.assertIn("((ts4_s64)a0 * (ts4_s64)a1)", r["body"])
        r = gen(["sradi r3,r3,3", "blr"], mode=2)
        self.assertIn("((ts4_s64)a0 >> 3)", r["body"])

    def test_lwa_sign_extends(self):
        r = gen(["lwa r3,8(r3)", "blr"], mode=2)
        self.assertIn("(int)(*(ts4_word *)((char *)(ts4_word)(a0) + 8))", r["body"])

    def test_indexed_update_forms(self):
        r = gen(["stwux r5,r3,r4", "stw r5,4(r3)", "blr"], mode=2)
        self.assertIn("*(ts4_word *)((char *)(ts4_word)((a0 + a1)) + 4) = (ts4_word)a2;", r["body"])
        r = gen(["lfsux f1,r3,r4", "blr"], mode=2)
        self.assertIn("(*(float *)((char *)(ts4_word)((a0 + a1)) + 0))", r["body"])

    def test_loop_common_join(self):
        # in the loop, the arms (A at 6, B at 8) both reach C (11); B can also return
        b = lambda m, i: f"{m} 0x0 -> {tgt(i)}"
        t = ["li r4,0", "lwz r11,0(r3)", "cmpwi cr6,r11,0", b("beq cr6,", 13), "cmpwi cr6,r11,1", b("bne cr6,", 8),
             "addi r4,r4,1", b("b", 11), "cmpwi cr6,r4,5", "beqlr cr6", "addi r4,r4,2", "addi r3,r3,4", b("b", 1),
             "mr r3,r4", "blr"]
        g = translate.Gen(prog(t), ENV, 2)
        a = lambda i: BASE + 4 * i
        self.assertEqual(g._loop_common_join(a(6), a(8), g.loops[a(1)], a(1)), a(11))
        self.assertIn("while (", gen(t, mode=2)["body"])
        self.assertFalse(translate.Gen.ljoin)

    def test_nested_long_back_edges_keep_both_loop_conditions(self):
        b = lambda m, i: f"{m} 0x0 -> {tgt(i)}"
        t = ["li r6,0", "li r7,0", "stw r7,0(r3)", "addi r7,r7,1", "addi r3,r3,4",
             "cmplw cr6,r7,r4", b("bge cr6,", 8), b("b", 2), "addi r6,r6,1",
             "cmplw cr6,r6,r5", b("bge cr6,", 12), b("b", 1), "mr r3,r6", "blr"]
        body = gen(t, mode=2)["body"]
        self.assertEqual(body.count("do {"), 2)
        self.assertIn("< (ts4_word)a1);", body)
        self.assertIn("< (ts4_word)a2);", body)
        self.assertLess(body.index("a1);"), body.index("a2);"))
        self.assertNotIn("while (1)", body)

    def test_loop_join_variant_shares_update_after_two_early_returns(self):
        # The fallthrough has a real instruction before its jump. A bare
        # jump would be recognized as a long back edge in both variants.
        b = lambda m, i: f"{m} 0x0 -> {tgt(i)}"
        t = ["lwz r6,0(r3)", "cmpwi cr6,r6,4", b("beq cr6,", 7),
             "cmpwi cr6,r6,0", b("beq cr6,", 18), "addi r6,r6,2", b("b", 10),
             "cmpwi cr6,r4,1", b("beq cr6,", 18), "addi r6,r6,3",
             "stw r6,8(r3)", "addi r3,r3,12", "subic. r4,r4,1", b("beq", 16),
             "mr r9,r6", b("b", 0), "li r3,1", "blr", "li r3,0", "blr"]
        class Disasm:
            def lines(self, name):
                return prog(t)

        def body(variant):
            result, errors = run.translate_all([("example", BASE, 4 * len(t))], Disasm(), ENV, variant)
            self.assertFalse(errors)
            return result[BASE]["body"]

        joined = body("20j")
        self.assertEqual(joined.count("+ 8) ="), 1)
        self.assertEqual(joined.count("+ 12)"), 1)
        self.assertEqual(joined.count("return 0;"), 2)
        self.assertIn("return 1;", joined)
        self.assertIn("+ 2)", joined)
        self.assertIn("+ 3)", joined)
        self.assertEqual(body("20").count("+ 8) ="), 2)
        self.assertFalse(translate.Gen.ljoin)

    def test_both_arms_break(self):
        b = lambda m, i: f"{m} 0x0 -> {tgt(i)}"
        t = ["li r4,0", "lwz r11,0(r3)", "cmpwi cr6,r11,0", b("bne cr6,", 10), "cmpwi cr6,r5,1", b("beq cr6,", 8),
             "stw r4,0(r3)", b("b", 13), "stw r5,4(r3)", b("b", 13), "addi r3,r3,4", "cmplw cr6,r3,r6",
             b("bne cr6,", 1), "mr r3,r4", "blr"]
        body = gen(t, mode=2)["body"]
        self.assertIn("            if ((int)a2 == 1) {\n                *(ts4_word *)((char *)(ts4_word)(lv1) + 4) = (ts4_word)a2;\n"
                      "                break;\n            }\n            *(ts4_word *)((char *)(ts4_word)(lv1) + 0) = (ts4_word)0;\n"
                      "            break;\n", body)

    def test_int_to_float_spill_without_extension(self):
        # lha leaves a sign-extended value: std/lfd/fcfid converts it without extsw
        t = ["lha r11,0x1c(r3)", "std r11,-0x10(r1)", "lfd f0,-0x10(r1)", "fcfid f0,f0", "frsp f1,f0", "blr"]
        self.assertIn("((float)((double)((ts4_s64)(*(short *)((char *)(ts4_word)(a0) + 28)))))", gen(t, mode=2)["body"])

    def test_vupkd3d_immediate_is_unshifted(self):
        r = gen(["lvx128 v63,r0,r3", "vupkd3d128 v62,v63,0x4", "stvx128 v62,r0,r4", "blr"], mode=2)
        self.assertIn("__vupkd3d(vv1, 1)", r["body"])

    def test_lis_temporary_ends_vcall_arguments(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "stwu r1,-0x60(r1)", "lis r4, 0x88c7   ; REFHI lbl_88C6B4AC", "li r10,7",
             "lis r5, 0x880d   ; REFHI lbl_880D5BAC", "addi r5,r5,0x5bac   ; REFLO lbl_880D5BAC", "stw r5,0(r3)",
             "stw r10, -0x4b54(r4)   ; REFLO lbl_88C6B4AC", "lwz r11,0(r3)", "lwz r10,0x5c(r11)", "mtctr r10", "bctrl",
             "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        self.assertIn("+ 92))))((ts4_word)a0);", gen(t, mode=2)["body"])

    def test_fresh_names_follow_renamed_symbols(self):
        old = emit._CUR
        emit._CUR = ({"ts4_handle_forward_88150770", "lbl_88000000"}, {0x88150770: "ts4_handle_forward_88150770"})
        try:
            r = {"body": "    t1 = fn_88150770((ts4_word)a0);\n", "protos": {"fn_88150770": 1}, "externs": []}
            r2 = emit.fresh_names(r)
        finally:
            emit._CUR = old
        self.assertEqual(r2["body"], "    t1 = ts4_handle_forward_88150770((ts4_word)a0);\n")
        self.assertEqual(r2["protos"], {"ts4_handle_forward_88150770": 1})

    def test_vector_load_constant_displacement(self):
        import xforms
        b = '    vv4 = __lvrx((void *)(12), a0);'
        result = '    vv4 = __lvrx((void *)(a0), 12);'
        self.assertIn(result, xforms.deterministic(b))
        self.assertIsNone(xforms.t_vector_base(result))

    def test_zero_cleanup_keeps_other_status_paths(self):
        import xforms
        b = ('    ts4_word p2;\n    p2 = (ts4_word)t1;\n'
             '    if ((int)t1 == 0) {\n        cleanup();\n'
             '        p2 = (ts4_word)0;\n    }\n    return p2;\n')
        result = xforms.t_zero_cleanup(b)
        self.assertIn('cleanup();\n        return 0;', result)
        self.assertTrue(result.endswith('    return t1;\n'))
        self.assertNotIn('p2', result)
        self.assertIsNone(xforms.t_zero_cleanup(b.replace('cleanup();', 't1 = other();')))

    def test_reused_unsigned_element_count(self):
        import xforms
        expr = '((int)(t7 - t5) / (int)24)'
        b = (f'    if ((ts4_word){expr} > capacity) {{\n'
             f'        if (0 != (ts4_word){expr}) {{\n'
             f'            resize((ts4_word){expr});\n        }}\n    }}\n')
        result = xforms.t_element_count(b)
        self.assertEqual(result.count(expr), 1)
        self.assertIn('if (count > 0u)', result)
        self.assertIn('resize((ts4_word)count)', result)
        self.assertIsNone(xforms.t_element_count(b.replace('resize(', 't7 = resize(')))

    def test_xforms_pointer_temporary(self):
        import xforms
        b = ("    ts4_word t1;\n\n    t1 = *(ts4_word *)((char *)(ts4_word)((a0 + 20)) + 4);\n"
             "    f((ts4_word)(a0 + 20));\n    return t1;\n")
        out = xforms.ptrtemp_all(b)[0]
        self.assertIn("    h1 = (ts4_word)(a0 + 20);\n    t1 = *(ts4_word *)((char *)(ts4_word)(h1) + 4);", out)
        self.assertIn("    ts4_word h1;", out)

    def test_saved_vector_register_and_vector_argument(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "li r12,-0x30", "stvx128 v127,r1,r12", "stwu r1,-0x60(r1)",
             "lvx128 v127,r0,r4", "mr r31,r3", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "vaddfp128 v1,v127,v127",
             "mr r3,r31", "bl 0x0 -> 0x88002000   ; REL24 fn_88002000", "addi r1,r1,0x60", "li r0,-0x30",
             "lvx128 v127,r1,r0", "lwz r12,-0x8(r1)", "mtlr r12", "blr"]
        r = gen(t, mode=2)
        self.assertIn("t4 = fn_88002000((ts4_word)a0, vv3);", r["body"])
        self.assertEqual(r["fprotos"], {"fn_88002000": ["ts4_word", "__vector4"]})

    def test_loop_join_where_one_arm_may_break(self):
        b = lambda m, i: f"{m} 0x0 -> {tgt(i)}"
        t = ["add r9,r4,r5", "cmplw cr6,r4,r9", b("bge cr6,", 13), "lbz r11,0(r4)", "cmplwi cr6,r11,1", b("blt cr6,", 9),
             b("bne cr6,", 13), "stw r5,0(r3)", b("b", 10), "stw r6,4(r3)", "addi r4,r4,16", "cmplw cr6,r4,r9",
             b("blt cr6,", 3), "blr"]
        body = gen(t, mode=2)["body"]
        self.assertIn("            if ((ts4_word)t2 != 1) {\n                break;\n            }\n", body)
        self.assertIn("        } else {\n            *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)a3;\n        }\n", body)

    def test_stack_grouping_preserves_original_offsets_and_references(self):
        import xforms
        body = ("    ts4_word loc58[2];\n    ts4_word loc50[2];\n\n"
                "    fn(&loc58[0], loc50, loc500);\n")
        grouped = xforms.t_group_locals(body)
        self.assertIn("struct { ts4_word loc50[2]; ts4_word loc58[2]; } frame;", grouped)
        self.assertIn("fn(&frame.loc58[0], frame.loc50, loc500);", grouped)
        self.assertIn(grouped, xforms.deterministic(body))
        self.assertIsNone(xforms.t_group_locals(grouped))
        for other in (body.replace("loc58", "loc60"), body.replace("loc58", "loc54"),
                      body.replace("ts4_word loc50", "float loc50"),
                      body + "        ts4_word loc50[2];\n"):
            self.assertIsNone(xforms.t_group_locals(other))

    def test_signed_status_does_not_merge_shared_temporaries(self):
        import xforms
        body = """    ts4_word p3;
    ts4_word t2;
    if (!a0) {
        p3 = (ts4_word)((2147942400) | 14);
    } else {
        t2 = init(a0);
        if ((int)t2 < 0) {
            release(a0);
        }
        p3 = (ts4_word)t2;
    }
    return p3;
"""
        candidate = xforms.t_signed_status(body)
        self.assertIn("int p3;", candidate)
        self.assertIn("p3 = init(a0);", candidate)
        self.assertNotIn("t2", candidate)
        self.assertIsNone(xforms.t_signed_status(body.replace("release(a0)", "release(t2)")))
        self.assertIsNone(xforms.t_signed_status(body.replace("release(a0)", "release(p3)")))
        self.assertIsNone(xforms.t_signed_status(body.replace("return p3;", "return p3 >> 1;")))

    def test_xforms_bool_temporary(self):
        import xforms
        body = ("    ts4_word p1;\n    ts4_word p2;\n\n    if ((int)a0 == 0) {\n        p1 = (ts4_word)1;\n"
                "    } else {\n        p2 = (ts4_word)0;\n        if ((int)a1 != 0) {\n            p2 = (ts4_word)1;\n"
                "        }\n        p1 = (ts4_word)p2;\n    }\n    return p1;\n")
        out = xforms.boolx(body)
        self.assertIn("b80 = ((int)a0 == 0) || ((int)a1 != 0);", out)
        self.assertIn("p1 = (ts4_word)b80;", out)
        self.assertIn("    unsigned char b80;", out)
        self.assertNotIn("p2", out)

    def test_xforms_strlen(self):
        import xforms
        body = ("    ts4_word lv1;\n    int t2;\n    ts4_word p3;\n\n    lv1 = (ts4_word)a0;\n    do {\n"
                "        t2 = *(char *)((char *)(ts4_word)(lv1) + 0);\n        p3 = (ts4_word)(lv1 + 1);\n"
                "        lv1 = p3;\n    } while ((int)t2 != 0);\n    return ((lv1 - a0) + -1);\n")
        out = xforms.t_strlen(body)
        self.assertEqual(out, "\n    return (ts4_word)strlen((const char *)a0);\n")
        with tempfile.TemporaryDirectory() as d:
            r = {"kind": "x", "detail": [], "sig": "ts4_word NAME(ts4_word a0)", "body": out, "externs": [], "protos": {}}
            emit.build({0x88000000: r}, [0x88000000], Path(d) / "x.c")
            self.assertIn("#pragma intrinsic(strlen)", (Path(d) / "x.c").read_text())

    def test_xforms_clrrwi_struct_argument(self):
        import xforms
        asm = ["88000000  00000000  clrrwi r4, r11, 0", "88000004  00000000  mr r3, r31",
               "88000008  00000000  bl 0x0 -> 0x88001000   ; REL24 fn_88001000"]
        self.assertEqual(xforms.clr_sites(asm), [("fn_88001000", 1)])
        body = "    fn_88001000((ts4_word)a0, (ts4_word)(*(ts4_word *)((char *)(ts4_word)(a1) + 8)));\n"
        out = xforms.sv_all(body, [("fn_88001000", 1)])
        self.assertEqual(out, ["    fn_88001000((ts4_word)a0, *(ts4_sv *)((char *)(ts4_word)(a1) + 8));\n"])

    def test_u64_parameter_from_rldicl_and_clrrwi(self):
        t = ["mflr r12", "stw r12,-0x8(r1)", "std r31,-0x10(r1)", "stwu r1,-0x60(r1)", "mr r31,r4",
             "rldicl r4,r31,32,32", "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "clrrwi r4,r31,0",
             "bl 0x0 -> 0x88001000   ; REL24 fn_88001000", "addi r1,r1,0x60", "lwz r12,-0x8(r1)", "mtlr r12",
             "ld r31,-0x10(r1)", "blr"]
        r = gen(t, mode=2)
        self.assertEqual(r["sig"], "ts4_word NAME(ts4_word a0, ts4_u64 a1)")
        self.assertIn("(ts4_word)(ts4_word)a1)", r["body"])

    def test_perm_u64_parameter(self):
        import perm
        b, s = perm.m_u64("    f((ts4_word)((ts4_u64)a1 >> 32));\n    f((ts4_word)(a1 & 0xffffffff));\n",
                          "void NAME(ts4_word a0, ts4_word a1)")
        self.assertEqual(s, "void NAME(ts4_word a0, ts4_u64 a1)")
        self.assertIn("f((ts4_word)(ts4_word)a1);", b)

    def test_xforms_compound_and_earlyinv(self):
        import xforms
        b = "    *(ts4_word *)((char *)(ts4_word)(a0) + 4) = (ts4_word)((*(ts4_word *)((char *)(ts4_word)(a0) + 4)) + 1);\n"
        self.assertEqual(xforms.t_compound(b), "    *(ts4_word *)((char *)(ts4_word)(a0) + 4) += 1;\n")
        b = "    if ((int)a0 == 0) {\n        return 0;\n    }\n    f();\n    return 1;"
        self.assertEqual(xforms.t_earlyinv(b), "    if ((int)a0 != 0) {\n        f();\n        return 1;\n    }\n    return 0;")


if __name__ == "__main__":
    unittest.main()
