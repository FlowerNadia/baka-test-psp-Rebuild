typedef struct {s8 active,state,mode,pad; s32 handle; s64 size; s32 blocks;} FileState;
extern char D_08951858[],D_08951880[];
extern void cri_loader_get_status(s32,s32*),cri_loader_query_source_size(s32,s64*),cri_report_error(s32,char*),cri_report_error_code(void*,char*,s32);
s32 crifs_poll_open_size(FileState *p){s32 output,state,result;union{u64 wide;struct{s32 one,mode;}s;}u;
if(p){if(p->active){if(p->size<0){cri_loader_get_status(p->handle,&output);u.wide=0;u.s.mode=p->mode;u.s.one=1;
if(u.s.mode!=u.s.one){state=output;result=0;if(state!=1)goto work;}
else{state=output;if(state!=1){result=0;if(state!=2){result=1;if(state==3){p->state=state;}else{
work:
if(state==3){p->state=state;result=1;p->size=0;p->blocks=0;}else{
cri_loader_query_source_size(p->handle,&p->size);p->blocks=p->size/2048;
if(p->size-(p->size/2048)*2048>0){p->blocks++;}result=1;
}}}}else result=1;}
}else result=1;}else{cri_report_error(0,D_08951858);result=0;}}
else{cri_report_error_code(p,D_08951880,-2);result=0;}return result;}