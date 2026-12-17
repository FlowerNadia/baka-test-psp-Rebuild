/* identical to cri_psp_io_set_handle_path (matched), with its names changed by decompdecomp */
extern s32 cri_psp_extra_open_flags;
extern s32 cri_psp_io_get_failure_mode(void);
extern void cri_set_non_ms_error_flag(s32);
void cri_psp_io_set_extra_open_flags(s32 a){cri_psp_extra_open_flags=a;}
s32 cri_psp_io_map_failure(void){s32 r=-1;if(cri_psp_io_get_failure_mode()!=1){r=-2;cri_set_non_ms_error_flag(1);}return r;}
s32 cri_psp_io_get_write_size(s32 *a,s32 *b){b[0]=a[12];b[1]=a[13];return 0;}
void write_word_at_0c(s32 *a,s32 b){a[3]=b;}