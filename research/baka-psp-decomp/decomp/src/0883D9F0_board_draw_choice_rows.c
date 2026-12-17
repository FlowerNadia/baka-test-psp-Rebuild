extern void sprite_draw_id_at(s32,s16,s16,s32,s32);
extern void sprite_draw_horizontal_strip_at(s32,u16,u16,s32,s32,s32);
extern void board_draw_panel(s32,s16,s16,s32,u16,s32);
void board_draw_choice_rows(s16 x,s16 y,u8 count,u8 sel,s32 color){
s32 pos=(s16)(y+sel*16);
s16 off=0;
s32 i=0;
s32 xx;
s16 right;
s32 yy;
s16 drawY;
s32 drawX;
board_draw_panel(1,x,y,56,count*16-2,color);
xx=x+6;
for(;i<count;off+=16,i++){
if(i!=sel)sprite_draw_horizontal_strip_at(91,xx,y+off+8,44,65535,color);
}
sprite_draw_horizontal_strip_at(266,xx,pos+6,52,65535,color);
yy=pos+8;
sprite_draw_horizontal_strip_at(88,xx,(u16)yy,44,65535,color);
drawX=(x-4)<<16;
drawY=yy;
sprite_draw_id_at(306,drawX>>16,drawY,65535,color);
right=x+68;
right-=4;
sprite_draw_id_at(307,right,drawY,65535,color);
}