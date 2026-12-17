/* identical to adxb_get_samples_per_block (matched), with its names changed by decompdecomp */
s32 adx_decode_job_get_block_count(void *p) { return *(s32 *)((u8 *)p + 0x10); }
s8 adxb_get_frame_bytes(void *p) { return *((s8 *)p + 0xF); }
s16 adxb_get_highpass_frequency(void *p) { return *(s16 *)((u8 *)p + 0x1C); }
s16 adxb_get_loop_count(void *p) { return *(s16 *)((u8 *)p + 0x24); }