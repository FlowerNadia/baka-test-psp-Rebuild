typedef struct {u8 p[0xcc];s16 x,y;u8 q[8];s32 index;} State82274;
extern State82274 options_scene_state;
extern u8 system_save_live[];
extern u32 sprite_resource_table[];
extern void options_make_alpha_colors(s32,s32*,s32*),render_set_vertex_depth(s32),sprite_set_active_resource(s32),texture_bind_with_offsets(u32,s32,s32);
extern void sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32);
extern void sprite_draw_tile_at(s32,void*,s32,s32,s32,s32);
extern void sprite_draw_id_at(s32,s32,s32,s32,s32);
void options_draw_switches(s32 arg){
 s32 alpha,other;
 State82274 *st;
 u16 index;u8 *base,*p;s32 row,j,n,id;u16 x,y;
 arg&=0xFFFF;
 st=&options_scene_state;
 n=st->index;
 base=system_save_live+0x1600;
 if(n-3<0)index=n+8;else index=n-3;
 p=base+index;
 options_make_alpha_colors(arg,&alpha,&other);
 render_set_vertex_depth(6);
 sprite_set_active_resource(12);
 texture_bind_with_offsets(sprite_resource_table[48]+12,0,0);
 y=st->y+44;
 for(row=0;row<7;row++){
  x=st->x+174;
  for(j=0;j<1;j++,index++){
   if(index>=11)index=0;
   id=11;if(row==3)id=8;
   sprite_draw_horizontal_strip_at(id&0xFFFF,x,y,200,0xFFFF,alpha);
   sprite_draw_tile_at(42,*p==1?(void*)0xAC0090:(void*)0xA00090,(s16)(x+122),(s16)(y+2),0xFFFF,alpha);
   sprite_draw_id_at(*p==1?62:63,(s16)(x+110),(s16)y,0xFFFF,alpha);
   sprite_draw_tile_at(43,*p==0?(void*)0xAC00A6:(void*)0xA000A6,(s16)(x+174),(s16)(y+2),0xFFFF,alpha);
   sprite_draw_id_at(*p==0?62:63,(s16)(x+162),(s16)y,0xFFFF,alpha);
   if(index+1>=11)p=base;else p++;
  }
  y+=28;
 }
}