# Delay-slot checks

`tools/src/eboot/delay_slots.py` runs after EBOOT assembly. It reads the
emitted EBOOT/PR code, Armips listing and symbols, and executable sections
from the imported ELF objects. It also checks native instructions beside
one-word hooks, including a branch immediately before a patched delay slot.

The checker rejects:

- Branches or jumps in delay slots.
- Pseudo-instructions that expand beyond the one-word slot.
- System, trap, coprocessor and HI/LO operations in slots.
- JALR instructions with the same target and link register.
- Unreviewed non-NOP handwritten or native slots.
- Unmapped instructions, overlapping code and stale policy entries.

`scripts/delay_slot_policy.json` lists allowed non-NOP slots by branch
signature and exact instruction word. Each entry has a reason in
`review_reasons`. Preserve argument setup and stack restoration when changing
hooks; replacing these slots with NOPs can change the call's behavior.

The subtitle object is built with `-fno-delayed-branch` to keep compiler
scheduled divides out of slots. Other simple compiler scheduled instructions
are checked from the emitted words.

Listing, symbols and reports: `3_patched/previews/delay-slots/`.
These checks do not establish hardware compatibility; physical PSP testing
is still needed.

References:

- [MIPS branch-delay semantics](https://devblogs.microsoft.com/oldnewthing/20180416-00/?p=98515)
- [Allegrex pipeline measurements](https://www.ppsspp.org/docs/psp-hardware/cpu/pipeline/)
- [VFPU hazards and errata](https://pspdev.github.io/vfpu-docs/)
