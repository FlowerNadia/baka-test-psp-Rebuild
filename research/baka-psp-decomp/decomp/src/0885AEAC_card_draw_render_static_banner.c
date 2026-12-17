extern s32 sprite_set_active_resource(s32);
extern s32 sprite_draw_id_at(s32,s32,s32,s32,s32);
extern s32 texture_bind_with_offsets(void*,s32,s32);
typedef struct {u8 pad[0x4a0];u8 *ptr;} MenuData;
extern MenuData sprite_resource_table;
void card_draw_render_static_banner(void){s32 index=-1;sprite_set_active_resource(0x4a);texture_bind_with_offsets(sprite_resource_table.ptr+12,0,0);sprite_draw_id_at(0x123,0x92,0xc2,0xffff,index);sprite_draw_id_at(0x122,0xa2,0xce,0xffff,index);}
typedef struct {u8 pad[13];s8 fieldD;u8 padE[4];u8 busy;} Anim;
extern s32 card_use_pick_tile_step(Anim*,u8);
extern s32 card_use_tile_effect_tick(Anim*);
s32 card_use_pick_tile_with_effect_tick(Anim*p,u8 k){u8 busy=p->busy;s32 result=0;if(busy==0){result=card_use_pick_tile_step(p,k);if(result==1){p->fieldD=0;p->busy=1;result=0;return result;}if(result==2)return 2;return result;}if(card_use_tile_effect_tick(p)){p->busy=0;result=1;}return result;}
typedef struct {s32 value;u8 pad[6];u16 shortValue;} Stat;
extern u8 board_player_table[];
extern Stat *items_get_or_default(void*,u8);
typedef struct {u8 pad[0x14];void(*seed)(s32);s32(*random)(s32);u8 pad1c[0x34];s32(*get)(void);} RandomFns;
extern RandomFns D_0893C00C;
s32 board_round_event_roll_point_loss(s32 unused,u8 kind){f32 v=(f32)items_get_or_default(board_player_table,kind)->shortValue;s32 low=(s32)(v*0.3f);s32 high=(s32)(v*0.5f);D_0893C00C.seed(D_0893C00C.get());return D_0893C00C.random(high-low)+low;}
s32 board_round_event_roll_cash_loss(s32 unused,u8 kind){f32 v=(f32)items_get_or_default(board_player_table,kind)->value;s32 low=(s32)(v*0.3f);s32 high=(s32)(v*0.6f);D_0893C00C.seed(D_0893C00C.get());return D_0893C00C.random(high-low)+low;}