extern s32 cri_read_job_default_chunk_size; void cri_read_job_set_default_chunk_size(s32 a){cri_read_job_default_chunk_size=a;}
extern s32 cpk_utf_get_string_by_name(s32,s32,const char*);
extern s32 cpk_utf_get_u16_by_name(s32,s32,const char*);
extern s32 cri_utf_get_s32(s32,s32,s32);
extern char D_089540AC[],D_089540B4[],D_089540BC[];
s32 cpk_gtoc_read_group(s32*a,s32*b,s32 c){b[0]=cpk_utf_get_string_by_name(a[1],c,D_089540AC);b[1]=cri_utf_get_s32(a[1],c,1);b[2]=cri_utf_get_s32(a[1],c,2);return 1;}
s32 cpk_gtoc_read_attribute(s32*a,s32*b,s32*c,s32 d){s32 r; if(a[6]<d){*b=0;*c=0;r=0;}else{*b=cpk_utf_get_string_by_name(a[3],d,D_089540B4);*c=cpk_utf_get_u16_by_name(a[3],d,D_089540BC);r=1;}return r;}
s32 cpk_gtoc_measure_path_component(s8*a,s32*b,s32*c){s32 i=*b,n=0,r;s8*p,ch;if(a[i]=='/'){*b=i+1;i=i+1;}p=a+i;
loop: ch=*p++;if(!((ch=='/') | (ch==0))){n++;goto loop;}*c=n;r=1;if(!n)r=0;return r;}