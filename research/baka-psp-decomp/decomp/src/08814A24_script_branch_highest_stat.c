typedef struct{u8 pad4[4];u8 (*script)[1];u8 pad8[4];u8 active;u8 padD;u8 error;} S6;extern S6 dialogue_script_state;
typedef struct{u8 pad[0x804];s16 weights[256];} T6;extern T6 scenario_session;typedef struct{u16 a,b,id;} C6;
extern s32 script_valid_stat_index(s32);extern u8*script_lookup_text_with_hook(u16);
void script_branch_highest_stat(void){s32 best=0,winner=255;S6*s=&dialogue_script_state;s32 count,off,id,weight,r,value;u8*p;
count=0;s->active=1;s->error=0;off=6;value=*(u16*)((u32)s->script+off);
while((s16)value!=-1){id=value&255;r=script_valid_stat_index(id);p=(u8*)s->script;if(r){weight=scenario_session.weights[id];if(best<weight){best=weight;winner=id;}}off+=2;value=*(u16*)((s32)p+off);count=(count+1)&255;}
if(((C6*)s->script)->id==winner)s->script=script_lookup_text_with_hook(((C6*)s->script)->b);else s->script+=count*2+8;}