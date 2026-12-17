"""Regression fixtures for hazards that a permissive emulator can conceal."""

import json
import struct
import tempfile
import unittest
from pathlib import Path
from unittest.mock import patch

from tools.src.eboot.delay_slots import audit_delay_slots, imported_sections


class DelaySlotAuditTests(unittest.TestCase):
    def audit(self, words, listing, reviews=None, reason_catalog=None):
        with tempfile.TemporaryDirectory() as directory:
            root = Path(directory)
            eboot = root / "eboot.bin"
            eboot.write_bytes(bytes(0xC0) + struct.pack("<%dI" % len(words), *words))
            pr, symbols, policy, source, report = [
                root / name
                for name in [
                    "pr.bin",
                    "linked.sym",
                    "policy.json",
                    "expanded.asm",
                    "audit.json",
                ]
            ]
            pr.write_bytes(bytes(4))
            symbols.write_text("")
            if reason_catalog is None:
                reason_catalog = {
                    row["reason"]: row["reason"] for row in (reviews or {}).values()
                }
            policy.write_text(
                json.dumps(
                    {
                        "review_reasons": reason_catalog,
                        "reviewed_non_nop_slots": reviews or {},
                    }
                )
            )
            source.write_text(
                "\n".join(
                    "%08X %s ; %s/tools/fixture.asm line %d"
                    % (address, asm, root.as_posix(), line)
                    for address, asm, line in listing
                )
            )
            with patch("tools.src.eboot.delay_slots.OBJECTS", ()):
                try:
                    result = audit_delay_slots(
                        source, symbols, eboot, pr, policy, report
                    )
                    return result, False
                except ValueError:
                    # Require the emitted-opcode report, not an unrelated setup failure.
                    return json.loads(report.read_text()), True

    def test_explicit_nop_slot(self):
        report, failed = self.audit([0x10000001, 0, 0], [(0x08804000, "b target", 1)])
        self.assertFalse(failed)
        self.assertEqual(report["branches"], 1)

    def test_nested_branch_even_when_slot_is_not_in_source_listing(self):
        for word in [
            0x08000000,
            0x0C000000,
            0x03E00008,
            0x45010000,
            0x49000000,
            0x50000000,
            0x04110000,
        ]:
            with self.subTest(word=hex(word)):
                report, failed = self.audit(
                    [0x10000001, word, 0], [(0x08804000, "b target", 1)]
                )
                self.assertTrue(failed)
                self.assertIn(
                    "control transfer in a delay slot", report["findings"][0]["errors"]
                )

    def test_patch_inside_original_branch_slot(self):
        report, failed = self.audit(
            [0x10800001, 0x08000000, 0], [(0x08804004, "j helper", 1)]
        )
        self.assertTrue(failed)
        self.assertEqual(report["findings"][0]["address"], 0x08804000)

    def test_multiword_constant_load_crosses_slot(self):
        report, failed = self.audit(
            [0x148A0002, 0x3C0A00A6, 0x254A0036, 0],
            [
                (0x08804000, "bne a0,t2,target", 1),
                (0x08804004, "lui t2,0xA6", 2),
                (0x08804008, "addiu t2,t2,0x36", 2),
            ],
        )
        self.assertTrue(failed)
        self.assertIn(
            "multi-instruction source operation crosses the delay slot",
            report["findings"][0]["errors"],
        )

    def test_complex_or_trapping_slot_is_rejected(self):
        for word in [0x0085001A, 0x0000000C, 0x0000000D, 0x44040000, 0x42000018]:
            with self.subTest(word=hex(word)):
                report, failed = self.audit(
                    [0x10000001, word, 0], [(0x08804000, "b target", 1)]
                )
                self.assertTrue(failed)
                self.assertIn(
                    "slot is not a simple integer ALU/load/store instruction",
                    report["findings"][0]["errors"],
                )

    def test_return_stack_restore_requires_exact_review(self):
        review = {
            "tools/fixture.asm:1": dict(
                branch_signature=0x03E00008,
                slot_word=0x27BD0020,
                reason="Restore the 32-byte return frame.",
            )
        }
        listing = [(0x08804000, "jr ra", 1), (0x08804004, "addiu sp,sp,32", 2)]
        _, failed = self.audit([0x03E00008, 0x27BD0020], listing, review)
        self.assertFalse(failed)
        report, failed = self.audit([0x03E00008, 0x27BD0030], listing, review)
        self.assertTrue(failed)
        self.assertTrue(
            any(
                "needs explicit review" in error
                for error in report["findings"][0]["errors"]
            )
        )

    def test_unknown_review_reason_is_rejected(self):
        review = {
            "tools/fixture.asm:1": dict(
                branch_signature=0x03E00008, slot_word=0x27BD0020, reason="unknown"
            )
        }
        listing = [(0x08804000, "jr ra", 1), (0x08804004, "addiu sp,sp,32", 2)]
        report, failed = self.audit(
            [0x03E00008, 0x27BD0020], listing, review, reason_catalog={}
        )
        self.assertTrue(failed)
        self.assertTrue(
            any(
                "needs explicit review" in error
                for error in report["findings"][0]["errors"]
            )
        )

    def test_jalr_target_link_alias_is_rejected(self):
        report, failed = self.audit([0x00802009, 0], [(0x08804000, "jalr a0,a0", 1)])
        self.assertTrue(failed)
        self.assertIn(
            "JALR target and link registers alias", report["findings"][0]["errors"]
        )

    def test_imported_local_function_is_covered(self):
        # ELF .text has a static function before the exported anchor. Auditing
        # exported symbols alone would skip that first function's delay slot.
        ident = b"\x7fELF\x01\x01\x01" + bytes(9)
        header = struct.pack(
            "<16sHHIIIIIHHHHHH", ident, 1, 8, 1, 0, 0, 52, 0, 52, 0, 0, 40, 4, 0
        )
        strings = b"\0anchor\0hidden\0"
        sections = [
            bytes(40),
            struct.pack("<10I", 0, 1, 6, 0, 212, 16, 0, 0, 4, 0),
            struct.pack("<10I", 0, 2, 0, 0, 228, 48, 3, 2, 4, 16),
            struct.pack("<10I", 0, 3, 0, 0, 276, len(strings), 0, 0, 1, 0),
        ]
        symbols = (
            bytes(16)
            + struct.pack("<IIIBBH", 8, 0, 8, 2, 0, 1)
            + struct.pack("<IIIBBH", 1, 8, 8, 0x12, 0, 1)
        )
        with tempfile.TemporaryDirectory() as directory:
            path = Path(directory) / "runtime.o"
            path.write_bytes(
                header + b"".join(sections) + bytes(16) + symbols + strings
            )
            result = imported_sections(path, {"anchor": 0x09900008})
        self.assertEqual(result[0]["address"], 0x09900000)
        self.assertEqual(result[0]["bytes"], 16)
        self.assertIn(
            "hidden", [function["name"] for function in result[0]["functions"]]
        )


if __name__ == "__main__":
    unittest.main()
