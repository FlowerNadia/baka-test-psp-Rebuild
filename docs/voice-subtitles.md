# Voice subtitles

Edit `scripts/Baka__Test_Portable_Voice_Cues.xlsx`, sheet **Voice cues**.
Rows contain the clip ID, speaker, context, Japanese transcription, English,
approval status and audio hash. Only `approved` rows are inserted.

The workbook covers 967 clips in 107 reaction groups from `union.cpk`.
These are separate from the scripted voices in `vo.cpk`. Check the Japanese
against the audio when reviewing drafts. To extract WAV files with vgmstream:

```
py -3.10 -m tools.src.subtitles.catalog --decoder path/to/vgmstream-cli.exe
```

Audio goes in `1_extracted/voice-cues`. The patch adds captions without
replacing the audio. Placement, margins, timing and fade are set in
`scripts/voice_subtitles.json`. Generated captions and page breaks are in
`3_patched/previews/voice-subtitles/catalog.json`.

The runtime hooks voice start at `088296AC` and drawing at `0882B12C`.
Captions follow the CRI playback clock; each of the two voice channels has
its own card. Replay restarts the caption, and stopping or replacing a voice
clears it. Scene changes clear both cards.

The 16 KiB font/card atlas uses a 64 KiB PR extension. PR is `0xB5800` bytes
at `098F4000`, with the font at `099AA000`. If changing the allocation, update
the request size, linked addresses and checksum together. See the
[PSP code reference](../research/baka-psp-decomp/README.md) for native tables
and function names.
