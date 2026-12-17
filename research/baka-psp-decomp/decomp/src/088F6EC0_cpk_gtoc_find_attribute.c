extern char D_089540B4[],D_089540BC[];
extern s32 libc_cstring_length(char*);
extern char *cpk_utf_get_string_by_name(s32,s32,char*);
extern s32 cpk_utf_get_u16_by_name(s32,s32,char*);
extern s32 cpk_compare_path_spans(char*,s32,char*,s32);
s32 cpk_gtoc_find_attribute(s32 *p,char *name,s32 *out,s32 *align){s32 n,i,v;char *s;if(!name){*out=-1;*align=-1;return 1;}*align=0;n=libc_cstring_length(name);for(i=0;i<p[6];i++){s=cpk_utf_get_string_by_name(p[3],i,D_089540B4);if(s&&n==libc_cstring_length(s)){if(cpk_compare_path_spans(name,n,s,n)==0){*out=i;v=cpk_utf_get_u16_by_name(p[3],i,D_089540BC);*align=v;if(v<=0)*align=1;return 1;}}}return 0;}