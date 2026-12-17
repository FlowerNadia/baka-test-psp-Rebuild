extern s32 cri_psp_extra_open_flags;
void cri_psp_io_set_extra_open_flags(s32 a){cri_psp_extra_open_flags=a;}
s32 cri_psp_io_get_write_size(s32*a,s32*b){s32 x=a[12],y=a[13];b[0]=x;b[1]=y;return 0;}