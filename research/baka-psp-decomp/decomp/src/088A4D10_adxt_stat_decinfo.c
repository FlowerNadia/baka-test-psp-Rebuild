typedef struct S_func_088A1948_arg0 {
    u8 unk_00[0x1]; s8 unk_01; s8 unk_02; s8 unk_03; void *unk_04; s32 unk_08; void *unk_0C; void *unk_10;
    u8 unk_14[0x24]; s32 unk_38; s16 unk_3C; s16 unk_3E; s16 unk_40; s16 unk_42; s16 unk_44; u8 unk_46[0x2];
    s32 unk_48; u8 unk_4C[0x4]; s32 unk_50; u8 unk_54[0xC]; s16 unk_60; u8 unk_62[0x12]; s32 unk_74; u8 unk_78[0x14];
    s32 unk_8C; s32 unk_90; s32 unk_94; u8 unk_98[0x10]; s8 unk_A8; u8 unk_A9[0x7]; s32 unk_B0; s32 unk_B4; s32 unk_B8; s32 unk_BC;
} S_func_088A1948_arg0;
void adx_output_set_playback_mode(void *, s32); void adx_output_set_channel_count(void *, s32); void adx_output_set_sample_rate(void *, s32); void adx_output_set_bits_per_sample(void *, s32);
void adx_output_set_total_samples_noop(void *, s32); void adx_output_format2_header_zero_stub(void *, s32); s32 adxsjd_get_samples_per_block(void *); s32 adxsjd_get_total_samples(void *);
s32 adxsjd_get_state(void *); void adxsjd_set_decode_sample_limit(void *, s32); void adxsjd_set_sample_limit_callback(void *, void (*)(void), S_func_088A1948_arg0 *);
void adxsjd_set_sample_limit(void *, s32); void adxsjd_set_segment_samples(void *, s32); void adxsjd_set_segment_bytes(void *, s32); s32 adxsjd_get_format(void *);
s32 adxsjd_get_sample_rate(void *); s32 adxsjd_get_channel_count(void *); s32 adxsjd_get_output_bits_per_sample(void *); s32 adxsjd_get_loop_count(void *); s32 adxsjd_get_loop_start_sample(void *);
void adxsjd_get_loop_end_sample(void *); s32 adxsjd_get_loop_end_byte(void *); s32 adxsjd_get_header_copy(void *); s32 adxstmf_get_state(s32);
void adxstmf_set_boundary_callback(s32, void (*)(void), S_func_088A1948_arg0 *); void adxstmf_set_boundary_sector(s32, s32);
void adxt_start_sector_range(S_func_088A1948_arg0 *, s32, s32, s32, s32); void adxt_stop_player(S_func_088A1948_arg0 *);
void adxt_set_output_pan(S_func_088A1948_arg0 *, s32, s16); void adxt_SetOutVol(S_func_088A1948_arg0 *, s16);
void adxt_decinfo_nonzero_pair_noop(S_func_088A1948_arg0 *, s32, s32); void adxt_decinfo_output_pair_noop(S_func_088A1948_arg0 *, s32 *, s32 *);
void adxt_peak_set_sample_rate(s32, s32); void adx_report_error_pair(s32 *, void *); void adx_format_afs_id_pair(s32, s8, void *, s32);
extern s32 D_0894A7D8; extern void (*adxt_decode_info_callback)(S_func_088A1948_arg0 *, s32, s32, s32);
extern void adxt_stream_boundary_callback(void); extern void adxt_advance_to_next_header(void); extern void adxt_begin_loop_segment(void);

void adxt_stat_decinfo(S_func_088A1948_arg0 *arg0) {
    char buf[32];
    s32 sector = 2048;
    s32 sp20, sp24;
    void (*var_5)(void);
    s32 temp_13, sfreq, nch, temp_21, temp_2, temp_2_3, temp_2_4, temp_4_2, temp_4_3, temp_lo, temp_lo_2, var_2;
    s8 temp_5;
    u32 temp_5_2;
    void *temp_17, *temp_4;

    temp_17 = arg0->unk_04;
    sp20 = 0;
    sp24 = 0;
    if ((u8) arg0->unk_02 < 2U && arg0->unk_A8 == 1) {
        if (adxstmf_get_state(arg0->unk_08) == 2) return;
        temp_4 = arg0->unk_10;
        if (__builtin_expect(temp_4 != NULL, 0)) ((void (**)(void *))*(void **)temp_4)[5](temp_4);
        adxt_start_sector_range(arg0, arg0->unk_B0, arg0->unk_B4, arg0->unk_B8, arg0->unk_BC);
        arg0->unk_A8 = 0;
    }
    temp_2 = adxsjd_get_state(temp_17);
    if (temp_2 == 2) {
            nch = adxsjd_get_channel_count(temp_17);
            temp_5 = arg0->unk_03;
            if (temp_5 < nch) {
                adx_format_afs_id_pair(nch, temp_5, buf, 0x10);
                adx_report_error_pair(&D_0894A7D8, buf);
                adxt_stop_player(arg0);
            } else {
                sfreq = adxsjd_get_sample_rate(temp_17);
                nch = adxsjd_get_loop_count(temp_17);
                if (adxsjd_get_format(temp_17) == 0xA) {
                    arg0->unk_48 = sfreq / (s32) arg0->unk_38;
                    var_2 = adxsjd_get_samples_per_block(temp_17);
                } else {
                    if (nch > 0) {
                        sfreq /= arg0->unk_38;
                        arg0->unk_48 = sfreq * 3;
                    } else {
                        temp_5_2 = (sfreq / (s32) arg0->unk_38) * 3;
                        arg0->unk_48 = (s32) (temp_5_2 + (temp_5_2 >> 0x1F)) >> 1;
                    }
                    var_2 = adxsjd_get_samples_per_block(temp_17) * 2;
                }
                temp_lo = ((s32) (arg0->unk_48 + var_2) / var_2) * var_2;
                arg0->unk_48 = temp_lo;
                adxsjd_set_decode_sample_limit(temp_17, temp_lo);
                if (nch > 0) {
                    if (arg0->unk_02 == 2) {
                        arg0->unk_50 = 0;
                    } else {
                        temp_2_3 = adxsjd_get_loop_end_byte(temp_17);
                        temp_13 = sector - temp_2_3 % sector;
                        arg0->unk_50 = temp_13;
                        arg0->unk_50 %= sector;
                        temp_lo_2 = (temp_2_3 + sector - 1) / sector;
                        arg0->unk_8C = temp_lo_2;
                        adxstmf_set_boundary_sector(arg0->unk_08, temp_lo_2);
                        adxstmf_set_boundary_callback(arg0->unk_08, &adxt_stream_boundary_callback, arg0);
                    }
                    adxsjd_get_loop_end_sample(temp_17);
                    temp_2_4 = adxsjd_get_loop_start_sample(temp_17);
                    arg0->unk_90 = temp_2_4;
                    adxsjd_set_sample_limit(temp_17, temp_2_4);
                    adxsjd_set_segment_bytes(temp_17, 0);
                    adxsjd_set_segment_samples(temp_17, 0);
                    var_5 = &adxt_begin_loop_segment;
                } else {
                    temp_4_2 = arg0->unk_08;
                    if (temp_4_2 != 0) adxstmf_set_boundary_sector(temp_4_2, 0x7FFFFFFF);
                    adxsjd_set_sample_limit(temp_17, adxsjd_get_total_samples(temp_17));
                    adxsjd_set_segment_bytes(temp_17, 0);
                    adxsjd_set_segment_samples(temp_17, 0);
                    var_5 = &adxt_advance_to_next_header;
                }
                adxsjd_set_sample_limit_callback(temp_17, var_5, arg0);
                sfreq = adxsjd_get_sample_rate(temp_17);
                nch = adxsjd_get_channel_count(temp_17);
                temp_21 = adxsjd_get_total_samples(temp_17);
                adx_output_set_bits_per_sample(arg0->unk_0C, adxsjd_get_output_bits_per_sample(temp_17));
                adx_output_set_sample_rate(arg0->unk_0C, sfreq);
                adx_output_set_channel_count(arg0->unk_0C, nch);
                adx_output_set_total_samples_noop(arg0->unk_0C, temp_21);
                adxt_SetOutVol(arg0, arg0->unk_40);
                { s32 *outA = &sp20; s32 *outB = &sp24; adxt_decinfo_output_pair_noop(arg0, outA, outB); }
                if ((sp20 != 0) || (sp24 != 0)) adxt_decinfo_nonzero_pair_noop(arg0, sp20, sp24);
                if (adxsjd_get_channel_count(arg0->unk_04) != 1) {
                    adxt_set_output_pan(arg0, 0, arg0->unk_42);
                    adxt_set_output_pan(arg0, 1, arg0->unk_44);
                } else {
                    adxt_set_output_pan(arg0, 0, arg0->unk_42);
                }
                temp_4_3 = arg0->unk_74;
                if (temp_4_3 != 0) adxt_peak_set_sample_rate(temp_4_3, sfreq);
                if (adxsjd_get_format(temp_17) != 2) {
                } else {
                    adx_output_format2_header_zero_stub(arg0->unk_0C, adxsjd_get_header_copy(temp_17));
                }
                adx_output_set_playback_mode(arg0->unk_0C, 1);
                if (adxt_decode_info_callback == NULL) {
                    arg0->unk_01 = 2;
                } else {
                    adxt_decode_info_callback(arg0, sfreq, nch, temp_21);
                    arg0->unk_01 = 2;
                }
            }
    } else if (temp_2 == 4) {
        arg0->unk_01 = 6;
    }
}