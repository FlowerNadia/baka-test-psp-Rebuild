typedef struct {u32 unk0;u16*pc;u8 pad[4];u8 active;u8 padD;u8 flag;u8 padF[17];u8 marks[3200];} ScriptState;extern ScriptState dialogue_script_state;extern s32 script_eval_branch_conditions(u16*,u16*);
void script_if(void){s32 one=1;ScriptState*s=&dialogue_script_state;u16 n,id;u16*p;s32 r;
s->active=one;s->flag=0;id=s->pc[1];if((r=script_eval_branch_conditions(s->pc+1,&n))!=0xffff){p=s->pc+n;s->pc=p;((ScriptState *)((u32)id+(u32)s))->marks[0]=one;}else{p=s->pc+n;s->pc=p;((ScriptState *)((u32)id+(u32)s))->marks[0]=0;
loop:{u16 op=*p;if(op>0xffdc)goto high;if(op>0xffda)goto pair;goto step;
high:{if(op<=0xffdd){u16 v=p[1];p+=2;if(v!=id){s->pc=p;goto loop;}return;}goto step;}
pair:{if(p[1]==id){s->pc=p+2;return;}p+=2;s->pc=p;goto loop;}
step:p++;s->pc=p;goto loop;}}}