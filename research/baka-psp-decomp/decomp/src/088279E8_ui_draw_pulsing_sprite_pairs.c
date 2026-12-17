typedef struct DrawEntry {u16 id; s16 x,y;u16 flag;} DrawEntry;
typedef struct DrawSet {DrawEntry e[4];}DrawSet;
typedef struct Anim16 {s16 value;u8 pad[14];}Anim16;
extern DrawSet ui_pulse_sprite_sets[];extern Anim16 ui_pulse_phases[2];extern u16 ui_pulse_set_index,ui_pulse_direction_mask;
extern void sprite_draw_id_at(u16,s16,s16,u16,u32);
extern void sprite_draw_centered_scale(u16,u16,u16,u16,u32,f32);
extern void sprite_trail_step(Anim16*,s32,s32),sprite_trail_scale_alpha(s16,s32,u32*);
extern s32 sprite_trail_reset_at_limit(Anim16*,s32,s32);
void ui_draw_pulsing_sprite_pairs(s16 x,s16 y,u16 delta,u16 next,u32 color){
 u32 c,alpha;
 DrawSet *p;
 s32 i;u16 offset;f32 scale;
 p=&ui_pulse_sprite_sets[ui_pulse_set_index];
 alpha=(color&0xFF000000)>>24;
 sprite_trail_step(ui_pulse_phases,512,16);
 for(i=0;i<2;i++){
  c=alpha;sprite_trail_scale_alpha(512-ui_pulse_phases[i].value,512,&c);
  s16 v=ui_pulse_phases[i].value;
  c|=0x909090;
  scale=((f32)v*0.001953125f*0.5f)+1.0f;
  u16 orient=p->e[0].flag;
  offset=(v*16)/512;
  u16 mask=ui_pulse_direction_mask;
  if(mask&1){
   if(orient==1){
    sprite_draw_centered_scale(p->e[0].id,(x+p->e[0].x)&65535,(y+p->e[0].y-offset)&65535,65535,c,scale);
    sprite_draw_centered_scale(p->e[1].id,(x+p->e[1].x)&65535,(y+p->e[1].y-offset)&65535,65535,c,scale);
   }else{
    sprite_draw_centered_scale(p->e[0].id,(x+p->e[0].x-offset)&65535,(y+p->e[0].y)&65535,65535,c,scale);
    sprite_draw_centered_scale(p->e[1].id,(x+p->e[1].x-offset)&65535,(y+p->e[1].y)&65535,65535,c,scale);
   }
  }
  if(ui_pulse_direction_mask&2){
   if(p->e[0].flag==1){
    sprite_draw_centered_scale(p->e[2].id,(x+p->e[2].x)&65535,(y+p->e[2].y+offset+delta)&65535,65535,c,scale);
    sprite_draw_centered_scale(p->e[3].id,(x+p->e[3].x)&65535,(y+p->e[3].y+offset+delta)&65535,65535,c,scale);
   }else{
    sprite_draw_centered_scale(p->e[2].id,(x+p->e[2].x+offset+delta)&65535,(y+p->e[2].y)&65535,65535,c,scale);
    sprite_draw_centered_scale(p->e[3].id,(x+p->e[3].x+offset+delta)&65535,(y+p->e[3].y)&65535,65535,c,scale);
   }
  }
 }
 sprite_draw_id_at(p->e[0].id,(s16)(x+p->e[0].x),(s16)(y+p->e[0].y),65535,color);
 sprite_draw_id_at(p->e[1].id,(s16)(x+p->e[1].x),(s16)(y+p->e[1].y),65535,color);
 if(p->e[0].flag==1){
  sprite_draw_id_at(p->e[2].id,(s16)(x+p->e[2].x),(s16)(y+p->e[2].y+delta),65535,color);
  sprite_draw_id_at(p->e[3].id,(s16)(x+p->e[3].x),(s16)(y+p->e[3].y+delta),65535,color);
 }else{
  sprite_draw_id_at(p->e[2].id,(s16)(x+p->e[2].x+delta),(s16)(y+p->e[2].y),65535,color);
  sprite_draw_id_at(p->e[3].id,(s16)(x+p->e[3].x+delta),(s16)(y+p->e[3].y),65535,color);
 }
 if(sprite_trail_reset_at_limit(ui_pulse_phases,512,16))ui_pulse_direction_mask=next;
}