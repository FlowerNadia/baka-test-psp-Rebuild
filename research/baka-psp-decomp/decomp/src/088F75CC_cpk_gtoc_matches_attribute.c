extern s32 cri_read_devices_init_flag;
s32 cri_read_devices_get_init_flag(void){return cri_read_devices_init_flag;}
u64 cpk_gtoc_get_layout_size(u32 *p){return *p;}
s32 cpk_gtoc_matches_attribute(u16 *p,s32 a){return ((a!=*p)&(~a!=0))==0;}
extern s32 cpk_utf_get_string_by_name(s32,s32,char *);
extern void cpk_compare_path_with_entry(s32,s32,s32);
extern s32 cri_utf_get_s32(s32,s32,s32);
extern char D_08953FE8[],D_0895403C[];
void cpk_gtoc_compare_member_path(s32 a,void *p,s32 c){s32 t,f;t=cri_utf_get_s32(*(s32*)((char*)p+8),cri_utf_get_s32(*(s32*)((char*)p+8),a,3),2);f=cpk_utf_get_string_by_name(**(s32**)((char*)p+28),t,D_0895403C);cpk_compare_path_with_entry(c,cpk_utf_get_string_by_name(**(s32**)((char*)p+28),t,D_08953FE8),f);}