# Movies

`Insert.py` rebuilds the prologue rules crawl (`MOV_PR.pmf`) and ending
credits (`ed.pmf`). The opening movie (`op.pmf`) is unchanged.

## Text sources

- Rules: `scripts/MOV_PR.ja.txt` and `scripts/MOV_PR.en.txt`. The older
  `scripts/MOV_PR.txt` is an incomplete transcription.
- Ending: `ed_*` rows in the EBOOT workbook's **UI additions** sheet.
  `scripts/ending_credits.json` sets their order and layout.

## Running separately

From the repository root:

```
py -3.10 -X utf8 -m tools.src.movie.rules_movie dump
py -3.10 -X utf8 -m tools.src.movie.rules_movie
py -3.10 -X utf8 -m tools.src.movie.credits_movie
py -3.10 -X utf8 -m tools.src.movie.credits_movie build
```

The first and third commands dump the originals to `1_extracted/movie`.
The others write PMFs to `3_patched/DATA`, with previews and reports in
`4_build/MOV_PR` and `4_build/ending-credits`.

Requires FFmpeg with libx264, .NET SDK 6 or newer, and the .NET 6 runtime.
A newer SDK alone does not supply that runtime; `dotnet --list-runtimes`
must include `Microsoft.NETCore.App 6.*`. Python dependencies are listed in
the [build instructions](../../../docs/build.md).

The rules crawl uses Windows Times New Roman Bold. `BAKA_FFMPEG` and
`BAKA_RULES_FONT` override the FFmpeg and font paths.

## Container details

Both builders reuse the original ATRAC3plus audio. The rules crawl has
120 frames at 30000/1001 fps; the ending has 1,530. Frame counts, audio and
decoded video are checked before replacing the output PMFs.

The ending uses zero B-frames. The muxer adapter takes each PES timestamp
from its first AVC access unit. Sources and attribution for the MIT-licensed
muxer are in `muxer/vendor/`.
