typedef struct {void*a;void*b;u32*indices;u32 count;} Table; extern Table sprite_resource_table[];extern s32 sprite_active_resource;
extern void sprite_draw_resized_uv_at(u16,s32,u16,u16,s16,u16,s32);
void sprite_draw_resized_at(u16 a,u16 b,u16 c,s16 d,u16 e,s32 f){Table*t=&sprite_resource_table[sprite_active_resource];if(a<t->count)sprite_draw_resized_uv_at(a,t->indices[a],b,c,d,e,f);}
typedef struct {s32 pad[3];u32 color;s16 x,y,z,w;} Config;extern Config sprite_tile_scratch;
void sprite_tile_set_pos_alpha_rgb(s16 a,s16 b,s32 c,s32 d,s32 e){((u8*)&sprite_tile_scratch)[15]=d;sprite_tile_scratch.color=(sprite_tile_scratch.color&0xff000000)|(e&0xffffff);sprite_tile_scratch.x=a;sprite_tile_scratch.y=b;sprite_tile_scratch.z=c;sprite_tile_scratch.w=0;}
extern u16 *blc_lookup_frame_pair(u16,u8);extern void blc_entry_build_frame(u16,u8,u8,u8);
void blc_build_character_frame(u16 a,u8 b,u8 c){u16*p=blc_lookup_frame_pair(a,b);blc_entry_build_frame(a,p[0]&255,p[1]&255,c);}
extern u8 D_08972968[],scenario_session[];extern s32 blc_load_character_step(u8,u8,u8);
s32 blc_load_party_step(u8 a,u8 b){if(blc_load_character_step(scenario_session[D_08972968[1]+0xd9c],D_08972968[1],b)){s32 n=D_08972968[1]+1;D_08972968[1]=n;if((u8)n>=a){D_08972968[1]=0;return 1;}}return 0;}