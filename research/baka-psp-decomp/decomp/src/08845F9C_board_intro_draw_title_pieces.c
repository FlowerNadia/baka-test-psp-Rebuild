typedef struct Assets {u8 pad[0x4A0];u8*p;}Assets;
typedef struct DrawState {u8 pad[8];u8 count;u8 pad9[35];s16 scale[12];}DrawState;
typedef struct Scene {u8 pad[46];u8 mode,index;}Scene;
typedef struct Coords {s16 x,y;}Coords;
typedef struct ScalePtr {u8 pad[44];s16 value;} ScalePtr;
typedef struct Ops {void*pad[3];f32(*value)(u8);}Ops;
extern Assets sprite_resource_table;extern u8 board_intro_state[];extern Scene scenario_session;extern Coords board_intro_title_positions[];extern Ops D_0893C00C;
void sprite_set_active_resource(s32);void texture_bind_with_offsets(void*,s32,s32);void board_intro_draw_rotating_title_piece(s16,s16,s16,s16,s32,f32);
static inline s32 getcount(DrawState*p){s32 n=p->count;return n+1;}
void board_intro_draw_title_pieces(s16 arg0,s16 arg1,s16 arg2){
Scene*scene;s16 y;DrawState*state;Ops*ops;s32 scale;ScalePtr*saved;
Coords*xy;ScalePtr*values;s32 atlas;s16 id,x,next;s32 b,a,i;
x=arg0;y=arg1;
sprite_set_active_resource(74);texture_bind_with_offsets(sprite_resource_table.p+12,1,1);i=0;scale=arg2;
state=(DrawState*)board_intro_state;if(i<getcount(state)){scene=&scenario_session;a=0;b=52;ops=&D_0893C00C;xy=board_intro_title_positions;values=(ScalePtr*)state;
do{
if(scene->mode==0){next=x+20;
if(i==0){id=scene->index*26+260;atlas=228;}
else if(i==1){id=scene->index*26+414;atlas=254;}
else {if(i==2){x=next;next=x+20;}id=b;atlas=228;}
}else{s16 yy;x=xy->x;yy=xy->y;id=a;atlas=254;next=x+20;y=yy;}
{ s16 v=values->value;u16 amount=scale*v/64;f32 f;saved=values;f=ops->value((u8)v);board_intro_draw_rotating_title_piece(x,y,(s16)amount,id,atlas,f);values=saved;}
i++;x=next;a+=26;b+=26;xy++;values=(ScalePtr*)((u8*)values+2);
}while(i<getcount(state));
}
}