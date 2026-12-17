; A successful, range-resolved stream request is the sole trigger. Keep the
; native channel, bank, character policy, volume, skip and random cue selection.
.definelabel subtitle_native_start,0x088E0D68
.definelabel subtitle_native_status,0x088A6350
.definelabel subtitle_native_pause,0x088A6318
.definelabel subtitle_native_clock,0x0882A864
.definelabel subtitle_native_bind,0x0882FB00
.definelabel subtitle_native_tile,0x0882FF98
.definelabel subtitle_native_depth,0x0882F948
.definelabel subtitle_native_set_depth,0x0882F934
.align 4
.importobj "tools/src/subtitles/generated/runtime.o"
.include "../subtitles/generated/data.inc"
