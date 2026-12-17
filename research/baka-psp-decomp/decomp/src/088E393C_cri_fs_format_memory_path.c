extern char D_08951B1C[],D_08951B28[],D_08951B34[];
extern s32 cri_report_error_code(s32,const char*,s32);
extern s32 cri_report_error(s32,const char*);
extern s32 cri_copy_path_if_fits(char*,s32,const char*);
extern s32 cri_fs_write_hex8(u32,char*,s32);
s32 cri_fs_format_memory_path(u32 address,s64 size,char *out,s32 length) {
 if(size<0 || out==0){cri_report_error_code(0,D_08951B1C,-2);return -2;}
 if(length<28){cri_report_error(0,D_08951B34);return -2;}
 cri_copy_path_if_fits(out,length,D_08951B28);
 cri_fs_write_hex8((u32)address,out+10,length-10);
 out[18]='.';
 cri_fs_write_hex8((u32)size,out+19,length-19);
 out[27]=0;
 return 0;
}