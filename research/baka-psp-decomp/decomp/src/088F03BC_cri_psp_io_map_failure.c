extern s32 cri_psp_extra_open_flags; extern s32 cri_psp_io_get_failure_mode(void); extern void cri_set_non_ms_error_flag(s32);
void cri_psp_io_set_extra_open_flags(s32 a){cri_psp_extra_open_flags=a;}
s32 cri_psp_io_get_write_size(s32*a,s32*b){s32 x=a[12],y=a[13];b[0]=x;b[1]=y;return 0;}
s32 cri_psp_io_map_failure(void){s32 r=-1;if(cri_psp_io_get_failure_mode()!=1){r=-2;cri_set_non_ms_error_flag(1);}return r;}