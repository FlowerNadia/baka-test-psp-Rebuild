/* identical to slot_draw_at (matched), with its names changed by decompdecomp */
extern void slot_draw_bank_transition(u8,s16,s16,s32,s32,s32);
extern void slot_draw_bank_transition(u8,s16,s16,s8,s16,s32);
void slot_draw_crossfade_at(u8 a,s16 b,s16 c){slot_draw_bank_transition(a,b,c,0,0,0);}
void slot_draw_slide_at(u8 a,s16 b,s16 c,s8 d,s16 e){slot_draw_bank_transition(a,b,c,d,e,1);}
void slot_draw_offset_crossfade_at(u8 a,s16 b,s16 c,s8 d,s16 e){slot_draw_bank_transition(a,b,c,d,e,0);}
typedef struct {u8 pad[0x3a0];s16 x,y;s32 data;u8 mode;s8 layer;s16 active;u8 pad2[7];u8 ready;} EventState;
extern EventState D_0896AC30;
void slot1_queue_deferred_draw(u8 a,u8 b,s32 c,s8 d,s16 e,s16 f){
if(a==1 && D_0896AC30.ready==1){D_0896AC30.x=e;D_0896AC30.y=f;D_0896AC30.data=c;D_0896AC30.mode=b;D_0896AC30.layer=d;D_0896AC30.active=1;}}
