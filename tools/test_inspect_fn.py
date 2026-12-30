#!/usr/bin/env python3
"""Unit tests for paired-single decoding and disassembly alignment in tools/inspect_fn.py."""
from __future__ import annotations

from pathlib import Path
import subprocess
import sys
import unittest
from unittest import mock

TOOLS_DIR = Path(__file__).resolve().parent
sys.path.insert(0, str(TOOLS_DIR))
import inspect_fn  # noqa: E402


def enc_psq_d(op: int, fr: int, ra: int, w_bit: int, i_reg: int, disp: int) -> int:
    return (
        ((op & 0x3F) << 26)
        | ((fr & 0x1F) << 21)
        | ((ra & 0x1F) << 16)
        | ((w_bit & 1) << 15)
        | ((i_reg & 7) << 12)
        | (disp & 0xFFF)
    )


def enc_psq_x(xo6: int, fr: int, ra: int, rb: int, w_bit: int, i_reg: int, rc: int = 0) -> int:
    return (
        (4 << 26)
        | ((fr & 0x1F) << 21)
        | ((ra & 0x1F) << 16)
        | ((rb & 0x1F) << 11)
        | ((w_bit & 1) << 10)
        | ((i_reg & 7) << 7)
        | ((xo6 & 0x3F) << 1)
        | (rc & 1)
    )


def enc_ps_a(xo5: int, frd: int, fra: int, frb: int, frc: int, rc: int = 0) -> int:
    return (
        (4 << 26)
        | ((frd & 0x1F) << 21)
        | ((fra & 0x1F) << 16)
        | ((frb & 0x1F) << 11)
        | ((frc & 0x1F) << 6)
        | ((xo5 & 0x1F) << 1)
        | (rc & 1)
    )


def enc_ps_x(xo10: int, rd: int, ra: int, rb: int, rc: int = 0) -> int:
    return (
        (4 << 26)
        | ((rd & 0x1F) << 21)
        | ((ra & 0x1F) << 16)
        | ((rb & 0x1F) << 11)
        | ((xo10 & 0x3FF) << 1)
        | (rc & 1)
    )


class TestDecodePairedSingle(unittest.TestCase):
    def test_psq_d_form_load_store(self) -> None:
        cases = [
            (enc_psq_d(56, 1, 3, 0, 0, 4), "psq_l f1, 4(r3), 0, qr0"),
            (enc_psq_d(56, 2, 0, 1, 7, -8), "psq_l f2, -8(0), 1, qr7"),
            (enc_psq_d(56, 31, 1, 0, 3, -2048), "psq_l f31, -2048(r1), 0, qr3"),
            (enc_psq_d(56, 0, 4, 1, 2, 2047), "psq_l f0, 2047(r4), 1, qr2"),
            (enc_psq_d(57, 5, 6, 1, 4, -16), "psq_lu f5, -16(r6), 1, qr4"),
            (enc_psq_d(60, 7, 8, 0, 5, 12), "psq_st f7, 12(r8), 0, qr5"),
            (enc_psq_d(60, 9, 0, 1, 1, 0), "psq_st f9, 0(0), 1, qr1"),
            (enc_psq_d(61, 10, 11, 0, 6, -4), "psq_stu f10, -4(r11), 0, qr6"),
        ]
        for word, expected in cases:
            with self.subTest(expected=expected, word=f"0x{word:08x}"):
                self.assertEqual(inspect_fn.decode_paired_single(word), expected)

    def test_psq_x_form_indexed(self) -> None:
        cases = [
            (enc_psq_x(6, 1, 3, 4, 0, 0), "psq_lx f1, r3, r4, 0, qr0"),
            (enc_psq_x(6, 2, 0, 5, 1, 7), "psq_lx f2, 0, r5, 1, qr7"),
            (enc_psq_x(7, 6, 7, 8, 1, 2), "psq_stx f6, r7, r8, 1, qr2"),
            (enc_psq_x(7, 9, 0, 10, 0, 3), "psq_stx f9, 0, r10, 0, qr3"),
            (enc_psq_x(38, 11, 12, 13, 0, 4), "psq_lux f11, r12, r13, 0, qr4"),
            (enc_psq_x(39, 14, 15, 16, 1, 5), "psq_stux f14, r15, r16, 1, qr5"),
        ]
        for word, expected in cases:
            with self.subTest(expected=expected, word=f"0x{word:08x}"):
                self.assertEqual(inspect_fn.decode_paired_single(word), expected)

        bad_rc = enc_psq_x(6, 1, 3, 4, 0, 0, rc=1)
        self.assertEqual(inspect_fn.decode_paired_single(bad_rc), f".long 0x{bad_rc:08x}")

    def test_ps_a_form_all_opcodes_and_operand_order(self) -> None:
        cases = [
            (enc_ps_a(10, 1, 2, 4, 3, 0), "ps_sum0 f1, f2, f3, f4"),
            (enc_ps_a(11, 1, 2, 4, 3, 1), "ps_sum1. f1, f2, f3, f4"),
            (enc_ps_a(12, 1, 2, 0, 3, 0), "ps_muls0 f1, f2, f3"),
            (enc_ps_a(13, 1, 2, 0, 3, 1), "ps_muls1. f1, f2, f3"),
            (enc_ps_a(14, 1, 2, 4, 3, 0), "ps_madds0 f1, f2, f3, f4"),
            (enc_ps_a(15, 1, 2, 4, 3, 1), "ps_madds1. f1, f2, f3, f4"),
            (enc_ps_a(18, 1, 2, 3, 0, 0), "ps_div f1, f2, f3"),
            (enc_ps_a(20, 1, 2, 3, 0, 1), "ps_sub. f1, f2, f3"),
            (enc_ps_a(21, 1, 2, 3, 0, 0), "ps_add f1, f2, f3"),
            (enc_ps_a(23, 1, 2, 4, 3, 0), "ps_sel f1, f2, f3, f4"),
            (enc_ps_a(24, 1, 0, 3, 0, 0), "ps_res f1, f3"),
            (enc_ps_a(25, 1, 2, 0, 3, 0), "ps_mul f1, f2, f3"),
            (enc_ps_a(26, 1, 0, 3, 0, 1), "ps_rsqrte. f1, f3"),
            (enc_ps_a(28, 1, 2, 4, 3, 0), "ps_msub f1, f2, f3, f4"),
            (enc_ps_a(29, 1, 2, 4, 3, 0), "ps_madd f1, f2, f3, f4"),
            (enc_ps_a(30, 1, 2, 4, 3, 0), "ps_nmsub f1, f2, f3, f4"),
            (enc_ps_a(31, 1, 2, 4, 3, 1), "ps_nmadd. f1, f2, f3, f4"),
        ]
        for word, expected in cases:
            with self.subTest(expected=expected, word=f"0x{word:08x}"):
                self.assertEqual(inspect_fn.decode_paired_single(word), expected)

        # Reserved fields on 2- and 3-operand A-form encodings must produce .long
        for bad in (
            enc_ps_a(12, 1, 2, 5, 3),  # ps_muls0 with frB != 0
            enc_ps_a(21, 1, 2, 3, 4),  # ps_add with frC != 0
            enc_ps_a(24, 1, 2, 3, 0),  # ps_res with frA != 0
            enc_ps_a(26, 1, 0, 3, 2),  # ps_rsqrte with frC != 0
        ):
            self.assertEqual(inspect_fn.decode_paired_single(bad), f".long 0x{bad:08x}")

    def test_ps_x_form_cmp_unary_merge_dcbzl(self) -> None:
        cases = [
            (enc_ps_x(0, 0 << 2, 1, 2), "ps_cmpu0 cr0, f1, f2"),
            (enc_ps_x(32, 3 << 2, 4, 5), "ps_cmpo0 cr3, f4, f5"),
            (enc_ps_x(64, 6 << 2, 7, 8), "ps_cmpu1 cr6, f7, f8"),
            (enc_ps_x(96, 7 << 2, 9, 10), "ps_cmpo1 cr7, f9, f10"),
            (enc_ps_x(40, 1, 0, 2, 0), "ps_neg f1, f2"),
            (enc_ps_x(72, 3, 0, 4, 1), "ps_mr. f3, f4"),
            (enc_ps_x(136, 5, 0, 6, 0), "ps_nabs f5, f6"),
            (enc_ps_x(264, 7, 0, 8, 1), "ps_abs. f7, f8"),
            (enc_ps_x(528, 1, 2, 3, 0), "ps_merge00 f1, f2, f3"),
            (enc_ps_x(560, 4, 5, 6, 1), "ps_merge01. f4, f5, f6"),
            (enc_ps_x(592, 7, 8, 9, 0), "ps_merge10 f7, f8, f9"),
            (enc_ps_x(624, 10, 11, 12, 1), "ps_merge11. f10, f11, f12"),
            (enc_ps_x(1014, 0, 3, 4, 0), "dcbz_l r3, r4"),
            (enc_ps_x(1014, 0, 0, 4, 0), "dcbz_l 0, r4"),
        ]
        for word, expected in cases:
            with self.subTest(expected=expected, word=f"0x{word:08x}"):
                self.assertEqual(inspect_fn.decode_paired_single(word), expected)

        for bad in (
            enc_ps_x(0, 1, 1, 2, 0),       # ps_cmpu0 reserved bits in crfD
            enc_ps_x(32, 0, 1, 2, 1),      # ps_cmpo0 Rc=1 invalid
            enc_ps_x(72, 1, 3, 2, 0),      # ps_mr with frA != 0
            enc_ps_x(1014, 1, 3, 4, 0),    # dcbz_l with rD != 0
            enc_ps_x(1014, 0, 3, 4, 1),    # dcbz_l with Rc=1
            enc_ps_x(500, 1, 2, 3, 0),     # unknown opcode-4 sub-opcode
        ):
            self.assertEqual(inspect_fn.decode_paired_single(bad), f".long 0x{bad:08x}")

    def test_non_ps_returns_none(self) -> None:
        for w in (0x60000000, 0x4E800020, 0x00000000, 0x80640010, 0xC0230004):
            self.assertIsNone(inspect_fn.decode_paired_single(w))


class TestDisassembleWordsAlignment(unittest.TestCase):
    def _fake_llvm_mc_run(self, known_asm: dict[int, str]):
        def runner(cmd, input=None, capture_output=True, text=True, **kwargs):
            out_lines = ["\t.text"]
            err_lines = []
            for lineno, raw in enumerate((input or "").splitlines(), start=1):
                parts = raw.strip().split()
                if len(parts) != 4:
                    continue
                word = (
                    (int(parts[0], 16) << 24)
                    | (int(parts[1], 16) << 16)
                    | (int(parts[2], 16) << 8)
                    | int(parts[3], 16)
                )
                if word in known_asm:
                    out_lines.append(f"\t{known_asm[word]}")
                else:
                    err_lines.append(f"<stdin>:{lineno}:1: warning: invalid instruction encoding")
            return subprocess.CompletedProcess(
                cmd, 0, "\n".join(out_lines) + "\n", "\n".join(err_lines)
            )

        return runner

    def test_alignment_preserved_with_mocked_llvm_mc(self) -> None:
        known = {
            inspect_fn._LLVM_MC_SENTINEL: "ori 31, 31, 23130",
            0x60000000: "nop",
            0x38600001: "li 3, 1",
            0x44010002: "sc",
            0x4E800020: "blr",
        }
        words = [
            0x60000000,                     # nop
            enc_psq_d(56, 1, 3, 0, 0, 4),   # psq_l (used to be dropped by llvm-mc!)
            0x38600001,                     # li 3, 1
            0x00000000,                     # invalid word dropped by llvm-mc
            enc_ps_a(21, 1, 2, 3, 0),       # ps_add (used to be misdecoded as vsel!)
            0x44010002,                     # sc with reserved bit set
            inspect_fn._LLVM_MC_SENTINEL,   # literal sentinel word in input
            enc_psq_d(60, 1, 3, 0, 0, 8),   # psq_st (used to be misdecoded as xsaddsp!)
            0x14000000,                     # another invalid word dropped by llvm-mc
            enc_ps_x(1014, 0, 3, 4),        # dcbz_l (dropped by llvm-mc)
            0x4E800020,                     # blr
        ]
        expected_asms = [
            "nop",
            "psq_l f1, 4(r3), 0, qr0",
            "li 3, 1",
            ".long 0x00000000",
            "ps_add f1, f2, f3",
            "sc",
            "ori 31, 31, 23130",
            "psq_st f1, 8(r3), 0, qr0",
            ".long 0x14000000",
            "dcbz_l r3, r4",
            "blr",
        ]

        with (
            mock.patch.object(inspect_fn, "_find_llvm_mc", return_value="/fake/llvm-mc"),
            mock.patch.object(subprocess, "run", side_effect=self._fake_llvm_mc_run(known)),
        ):
            lines = inspect_fn.disassemble_words(words, 0x0228C944)

        self.assertEqual(len(lines), len(words))
        for i, (line, word, expected_asm) in enumerate(zip(lines, words, expected_asms)):
            expected_line = f"0x{0x0228C944 + i * 4:08x}:  {word:08x}    {expected_asm}"
            self.assertEqual(line, expected_line)

    def test_fallback_when_framing_unexpected(self) -> None:
        # Simulate a degenerate tool output where a non-sentinel word echoes the sentinel string.
        known = {
            inspect_fn._LLVM_MC_SENTINEL: "ori 31, 31, 23130",
            0x38600001: "ori 31, 31, 23130",
            0x4E800020: "blr",
        }
        words = [0x38600001, 0x00000000, 0x4E800020]
        with (
            mock.patch.object(inspect_fn, "_find_llvm_mc", return_value="/fake/llvm-mc"),
            mock.patch.object(subprocess, "run", side_effect=self._fake_llvm_mc_run(known)),
        ):
            lines = inspect_fn.disassemble_words(words, 0x02000000)

        self.assertEqual(
            lines,
            [
                "0x02000000:  38600001    ori 31, 31, 23130",
                "0x02000004:  00000000    .long 0x00000000",
                "0x02000008:  4e800020    blr",
            ],
        )

    def test_without_llvm_mc_still_decodes_ps_and_preserves_alignment(self) -> None:
        words = [0x60000000, enc_psq_d(56, 1, 3, 0, 0, 4), 0x4E800020]
        with mock.patch.object(inspect_fn, "_find_llvm_mc", return_value=None):
            lines = inspect_fn.disassemble_words(words, 0x02000100)
        self.assertEqual(
            lines,
            [
                "0x02000100:  60000000",
                "0x02000104:  e0230004    psq_l f1, 4(r3), 0, qr0",
                "0x02000108:  4e800020",
            ],
        )

    def test_empty_input(self) -> None:
        self.assertEqual(inspect_fn.disassemble_words([], 0x02000000), [])

    def test_real_llvm_mc_integration(self) -> None:
        if not inspect_fn._find_llvm_mc():
            self.skipTest("llvm-mc not installed")

        words = [
            0x60000000,                     # nop
            enc_psq_d(56, 1, 3, 0, 0, 4),   # psq_l f1, 4(r3), 0, qr0
            0x38600001,                     # li 3, 1
            0x00000000,                     # invalid word
            enc_ps_a(21, 1, 2, 3, 0),       # ps_add f1, f2, f3
            enc_psq_x(6, 1, 3, 4, 0, 0),    # psq_lx f1, r3, r4, 0, qr0
            enc_psq_d(60, 1, 3, 0, 0, 4),   # psq_st f1, 4(r3), 0, qr0
            0x44010002,                     # sc (reserved bit set)
            inspect_fn._LLVM_MC_SENTINEL,   # sentinel itself
            enc_ps_x(1014, 0, 3, 4),        # dcbz_l r3, r4
            0x4E800020,                     # blr
        ]
        lines = inspect_fn.disassemble_words(words, 0x0228C944)
        self.assertEqual(len(lines), len(words))
        expected = [
            "0x0228c944:  60000000    nop",
            "0x0228c948:  e0230004    psq_l f1, 4(r3), 0, qr0",
            "0x0228c94c:  38600001    li 3, 1",
            "0x0228c950:  00000000    .long 0x00000000",
            "0x0228c954:  1022182a    ps_add f1, f2, f3",
            "0x0228c958:  1023200c    psq_lx f1, r3, r4, 0, qr0",
            "0x0228c95c:  f0230004    psq_st f1, 4(r3), 0, qr0",
            "0x0228c960:  44010002    sc",
            "0x0228c964:  63ff5a5a    ori 31, 31, 23130",
            "0x0228c968:  100327ec    dcbz_l r3, r4",
            "0x0228c96c:  4e800020    blr",
        ]
        self.assertEqual(lines, expected)


if __name__ == "__main__":
    unittest.main()
