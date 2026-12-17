typedef struct{s16 x,y;} SVec;typedef struct{s16 x,y,w,h;} SRect;typedef struct{s32 a,b,c;u32 count;}DrawTable;extern DrawTable sprite_resource_table[];extern s32 sprite_active_resource;
void sprite_draw_scaled_uv_about_point(u16,s32,s16,s16,s16,s16,s32,f32);s32 sprite_get_width(u16);s16 sprite_get_height(u16);void sprite_draw_scaled_size_about_point(u16,SRect*,s32,s16,s16,s16,s16,s32,f32);
void sprite_draw_strip_about_point(u16 id,u16 width,SVec pos,SVec size,s32 mode,f32 scale){SRect rect;s32 base=id;s16 x=pos.x;
if((u32)base<sprite_resource_table[sprite_active_resource].count){u16 drawid=base;
sprite_draw_scaled_uv_about_point(drawid,-1,x,pos.y,size.x,size.y,mode,scale);
x+=sprite_get_width(drawid);drawid=base+1;
rect.w=width;rect.h=sprite_get_height(drawid);
sprite_draw_scaled_size_about_point(drawid,&rect,-1,x,pos.y,size.x,size.y,mode,scale);
x+=width;drawid=base+2;sprite_draw_scaled_uv_about_point(drawid,-1,x,pos.y,size.x,size.y,mode,scale);
pos.y+=sprite_get_height(drawid);}}