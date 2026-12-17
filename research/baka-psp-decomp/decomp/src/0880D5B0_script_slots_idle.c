extern u8 dialogue_script_state[];extern s32 script_resolve_slot_selector(u16);
typedef struct{u8 p[0x972];s16 base;u8 p974[0x16];s16 target;u8 p98c[0x18];u16 time,count;u8 p9a8[0x15];u8 mode;u16 flags;} Rec;
void script_slot_start_move(u16 a,u16 b,s16 c,u16 d){s32 n=a;if(n<7){Rec*p=(Rec*)(n*104+dialogue_script_state);p->mode=b;p->target=p->base+c;p->count=0;p->time=d;p->flags|=64;}}
void script_slots_start_move(u16 a,u16 b,s16 c,u16 d){s32 i;if(a==65535){for(i=2;i<7;i++)script_slot_start_move((u16)i,b,c,d);}else{s32 n=script_resolve_slot_selector(a);if(n<7)script_slot_start_move(n,b,c,d);}}
s32 script_slots_idle(u16 a){s32 n,i,count;Rec*p;if(a==65535){i=1;count=0;p=(Rec*)(dialogue_script_state+104);do{if(p->flags==0)count++;i++;p=(Rec*)((u8*)p+104);}while(i<7);return i==count+1;}n=script_resolve_slot_selector(a);switch(n<7){case 0:return 1;default:return ((Rec*)(n*104+dialogue_script_state))->flags==0;}}
extern void slot_reset_decode_state(void),slot_set_transition_override(u8,s32),slots_set_force_image_refresh(s32),slot_set_deferred_draw_mode(s32);
typedef struct {u8 pad[0x250];u16 id;} Reset;
void dialogue_reset_slots(void){Reset*p;u16 empty;s32 i;slot_reset_decode_state();i=0;empty=65535;p=(Reset*)dialogue_script_state;do{slot_set_transition_override((u8)i,0);p->id=empty;dialogue_script_state[i+0x248]=0;i++;p=(Reset*)((u8*)p+2);}while(i<7);dialogue_script_state[0x260]=0;dialogue_script_state[0x261]=0;slots_set_force_image_refresh(0);slot_set_deferred_draw_mode(0);}
