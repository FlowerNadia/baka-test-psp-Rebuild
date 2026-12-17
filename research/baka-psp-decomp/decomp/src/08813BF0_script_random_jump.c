typedef struct {s32 unk;u16*list;u32 unk8;u8 active,pad,flag;} State;
extern State dialogue_script_state;
typedef struct {u8 pad[48];s32(*get)(void);} CallTableA;
typedef struct {u8 pad[20];void(*seed)(s32);s32(*random)(s32);} CallTableB;
extern CallTableA scene_api;extern CallTableB D_0893C00C;
extern u16*script_lookup_text_with_hook(u16);
void script_random_jump(void){u8 count=0;u8 r;u16 *p;dialogue_script_state.active=1;dialogue_script_state.flag=0;D_0893C00C.seed(scene_api.get());r=D_0893C00C.random(100);p=(u16*)((u8*)dialogue_script_state.list+2);while((s16)*p!=-1){p++;count++;}dialogue_script_state.list=script_lookup_text_with_hook((dialogue_script_state.list+1)[(u8)(r%count)]);}