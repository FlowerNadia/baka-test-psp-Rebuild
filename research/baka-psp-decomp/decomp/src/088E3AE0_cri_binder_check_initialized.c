extern void cri_report_error(s32,char*),cri_report_error_code(s32,char*,s32);
extern char D_08951818[],D_089519A0[],D_089519AC[],D_08951BB8[];
extern s32 D_08AE6E0C;
extern s64 crifs_get_path_size64(char*);
extern s32 cri_group_loader_extra_handle_count(s32);
s32 crifs_get_path_size_low(char*p){if(p)return (s32)crifs_get_path_size64(p);cri_report_error_code(0,D_08951818,-2);return 0;}
s32 cri_fs_validate_config(s32*p){if(p[1]<0||p[2]<0||p[3]<0||p[4]<0||p[5]<0||p[6]<0||p[7]<0||p[8]<0){cri_report_error_code(0,D_089519A0,-2);return -2;}if(p[8]==0)cri_report_error(1,D_089519AC);return 0;}
void cri_fs_count_secondary_handles(s32*p,s32*out){s32 n=cri_group_loader_extra_handle_count(p[3]);*out=p[1]+p[6]+n+p[4]+1;}
s32 cri_binder_check_initialized(void){if(!D_08AE6E0C){cri_report_error(1,D_08951BB8);return -1;}return 0;}
