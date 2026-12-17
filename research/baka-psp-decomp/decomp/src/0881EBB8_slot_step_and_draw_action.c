typedef struct {u32 lo,hi;} Pair;typedef struct {u8 p0[0x26];u16 code;u8 p1[7];u8 id;u8 p2[0x22];u8 slot[2];u8 p3[6];u8 action,active;u16 mask,ref;u64 times[4];} Rec;
extern struct{Rec rec[7];u8 pad[0x4c];u8 enabled;}D_0896AC30;
typedef struct{u8 data[56];}Asset;extern Asset D_08933E90[];
extern void slot_action_play_se(s32),slot_action_effect_draw(s32,void*,void*,s32,s32,s32),slot_set_action(s32,s32);
extern s32 slot_action_step_counter(s32,void*);
void slot_step_and_draw_action(u8 id,s16 x,s16 y,s32 flags){s32 off=id<<7;Rec*p=(Rec*)(off+(u32)&D_0896AC30);if(p->action<9 && p->ref<84){u8 active=p->active;void*t=(void*)(off+(u32)&D_0896AC30.rec[0].times[3]);if(active==0){slot_action_play_se(p->action);p->active=1;}if(slot_action_step_counter(p->action,t)){slot_set_action(id,255);return;}slot_action_effect_draw(p->action,&D_08933E90[p->ref],t,x,y,flags);}}