extern void sprite_draw_id_at(s32,s16,s16,u16,s32);
extern void sprite_draw_horizontal_strip_at(u16,u16,u16,s32,u16);
extern void ui_draw_two_digits_at(s32,s32,s16,s16,s32,s32);
void extras_draw_track_number(s16 a,u8 b,u8 c,s16 x,s16 y,s32 z){s32 icon,kind;s16 yy;sprite_draw_horizontal_strip_at(a,x+32,y+4,30,65535);icon=0x76;yy=y+6;if(b)icon=0x75;sprite_draw_id_at(icon,x+34,yy,65535,z);kind=13;if(b)kind=12;ui_draw_two_digits_at(kind,c+1,x+52,yy,z,3);}