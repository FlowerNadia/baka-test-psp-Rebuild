extern void cri_thread_create_start(s32,s32,s32,s32,s32,s32);
void cri_thread_start_default_stack(s32 a,s32 b,s32 c,s32 d,s32 e){cri_thread_create_start(a,b,0,c,d,e);}
void crilayla_read_body_size(u8*a,u32 b,s32*c){s32 v=-1;if(b>=4)v=a[8]|(a[9]<<8)|(a[10]<<16)|(a[11]<<24);*c=v;}
void crilayla_read_sizes(u8*a,s32 b,s32*c,s32*d){*c=a[8]|(a[9]<<8)|(a[10]<<16)|(a[11]<<24);*d=a[12]|(a[13]<<8)|(a[14]<<16)|(a[15]<<24);}
extern char D_08954EAC[],D_08954EC8[];
extern void cri_report_error(s32,char*),cri_utf_free(s32,s32);
void cri_utf_free_row_index(u8*a,u32 b){
 s32 n=b*8;u8*p=a+12+n;char*error=D_08954EAC;s32 v;
 if(b<4 && (v=*(s32*)(p+48),error=D_08954EC8,v!=0)){
 s32 ctx=*(s32*)a;
 if(ctx)cri_utf_free(ctx,v);
 *(s32*)(p+48)=0;*(s32*)(a+n+56)=-1;
 }else cri_report_error(0,error);
}