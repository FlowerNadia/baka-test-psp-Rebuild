# Unmodified open PSMF muxer sources

Copied from [OAleex/pmftools-plus](https://github.com/OAleex/pmftools-plus)
at commit `26897c95c53fcc4df1c4119ef0f8e297620683fa`:

- `src/oMPSComposer/oMPSComposer/Muxer/MpsMuxer.cs`
- `src/oMPSComposer/oMPSComposer/Muxer/ElementaryStreamIndex.cs`
- `src/oMPSComposer/oMPSComposer/Encoder/AtracReader.cs`

These three files are unchanged. Their MIT license and modification notice are
preserved in `LICENSE`. The parent directory adds a small command-line adapter
and an SDK project. It accepts pre-encoded H.264 and the original ATRAC access
units, so this project does not need or distribute `at3tool.exe`.
