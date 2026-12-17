extern s32 sprite_draw_id_at(s32,s16,s16,s32,s32),sprite_draw_x_advance_at(s32,s16,s16,s16,s32,s32),sprite_draw_y_advance_at(s32,s16,s16,s16,s32,s32),sprite_draw_resized_at(s32,s32,s32,s16,s32,s32),sprite_get_width(s32),sprite_get_height(s32);
void save_menu_draw_nine_slice(s16 id,s16 x,s16 y,s16 w,s16 h,s32 color){s16 x1,y1,x2,y2,x3,t;s32 base=id&65535;
sprite_draw_id_at(base,x,y,65535,color);
x1=x+sprite_get_width(base);
sprite_draw_x_advance_at((id+1)&65535,w,x1,y,65535,color);
t=x1+w;sprite_draw_id_at((id+2)&65535,t,y,65535,color);
y1=y+sprite_get_height(base);
sprite_draw_y_advance_at((id+3)&65535,h,x,y1,65535,color);
x2=x+sprite_get_width(base);
sprite_draw_resized_at((id+4)&65535,w&65535,h&65535,x2,y1&65535,color);
t=x2+w;sprite_draw_y_advance_at((id+5)&65535,h,t,y1,65535,color);
y2=y1+h;
sprite_draw_id_at((id+6)&65535,x,y2,65535,color);
x3=x+sprite_get_width(base);
sprite_draw_x_advance_at((id+7)&65535,w,x3,y2,65535,color);
t=x3+w;sprite_draw_id_at((id+8)&65535,t,y2,65535,color);}