typedef struct {u32 lo,hi;} Pair;typedef struct {u8 p0[0x26];u16 code;u8 p1[7];u8 id;u8 p2[0x22];u8 slot[2];u8 p3[6];u8 action,active;u16 mask,ref;u64 times[4];} Rec;
extern struct{Rec rec[7];u8 pad[0x4c];u8 enabled;}D_0896AC30;
extern u64 D_08935160;extern void slot_action_stop_se(s32);extern void slot_set_action(s32,s32);
void slot_set_action_by_id(u8 arg0,u8 arg1){s32 id=arg0;s32 action=arg1;s32 found=0;s32 i=3;Rec*p=&D_0896AC30.rec[3];do{u8 x=p->id;if(x!=255&&x==id)found=i&255;i++;p++;}while(i<7);if(found)slot_set_action(found,action);}