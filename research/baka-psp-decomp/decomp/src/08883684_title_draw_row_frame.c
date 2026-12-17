void sprite_draw_x_advance_at(s32,s32,s16,s16,s32,s32);
void sprite_draw_resized_at(s32,s32,s32,s16,u16,s32);
s32 sprite_get_height(s32);
static inline s32 narrow6(u32 v){return (u16)v;}
void title_draw_row_frame(u16 id,s16 x,s16 y,u16 width,s32 color) {
s32 yy=y, w=width;
if(w && (color&0xFF000000)) {
u32 base=id;
s32 id0=narrow6(base);
s16 pos_y=yy;
sprite_draw_x_advance_at(id0,248,x,pos_y,65535,color);
s16 step=sprite_get_height(id);
sprite_draw_resized_at((base+1)&65535,248,w,(s16)x,yy+step,color);
s16 offset=step+w;
u32 id2=(base+2)&65535;
pos_y=yy+offset;
sprite_draw_x_advance_at(id2,248,(s16)x,pos_y,65535,color);
}
}
