extern struct {u8 pad[0x54];s16 y;} setup_scene_state;
extern struct {u8 pad[0x6a0];u8 *p;} sprite_resource_table;extern u8 system_save_live[];
extern u8 D_00FFFFFF[],D_01080030[];
extern s32 character_unlock_requirements_met(s32,void*),setup_character_heading_length(s32);
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_draw_horizontal_strip_at(u16,s32,s32,s32,s32,u32),sprite_draw_id_at(u16,s32,s32,s32,u32),ui_draw_three_digits_at(u16,s32,s32,s32,u32,s32),sprite_draw_tile_at(u16,s32,s32,s32,s32,u32),setup_draw_help_rows(s32,s32,s32,s32,u8,u32,s32,s32);
static inline s16 add_coord(s32 a,s32 b){return a+b;}
void setup_draw_character_help(u8 id,u8 alpha){
  s16 y,top,w,half,left,q;
  u32 color;
  u8 flag;
  s16 sy1,sy2,sy3,sy4,sy5,sy6,sy7,sy8;
  s32 value,uv,scale,ax,pos;
  u8 *tex;
  if(id<9&&alpha){
    y=setup_scene_state.y+0x110;
    color=(alpha<<24)|(u32)D_00FFFFFF;
    if(y<480){
      sprite_set_active_resource(0x6a);
      texture_bind_with_offsets(sprite_resource_table.p+12,0,0);
      ax=(u16)y;sy1=0x2c;sprite_draw_horizontal_strip_at(0x94,ax,sy1,0xa2,0xffff,color);
      q=y+8;sy2=0x34;sprite_draw_id_at(0x99,q,sy2,0xffff,color);
      q=y+32;sy3=0x36;value=id+1;ui_draw_three_digits_at(0x17,value,q,sy3,color,3);
      if(character_unlock_requirements_met(id,system_save_live+0x15d8)){
        top=y+12;
        scale=0x240000;
        uv=(id&1)*92+(id>>1)*scale;
        tex=D_01080030;
        uv=uv+(s32)tex;
        sy4=0x58;
        sprite_draw_tile_at(0x97,uv,top,sy4,0xffff,color);
        pos=y+108;
        sy5=0x36;
        uv=(id%3)*74+(id/3)*0x580000;
        sprite_draw_tile_at(0x93,uv,(s16)pos,sy5,0xffff,color);
        sy6=0x96;sprite_draw_id_at(0x98,top,sy6,0xffff,color);
        w=(9-setup_character_heading_length(id))*12;
        half=w/2;
        pos=y+68;left=(s16)pos;
        sy7=0x97;flag=0;
        setup_draw_help_rows(add_coord(left,half),sy7,14,14,flag,color,0,1);
        sy8=176;setup_draw_help_rows(top,sy8,18,14,0,color,1,255);
      }
    }
  }
}