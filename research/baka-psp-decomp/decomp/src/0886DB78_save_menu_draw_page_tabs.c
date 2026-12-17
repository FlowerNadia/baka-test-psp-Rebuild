typedef struct {u8 pad[0x848];u8 active,timer,left,right;u8 pad2[4];s32 pos;u8 pad3[0x10];u8 mode;u8 pad4[0xD];s8 selection;} UI;
extern UI savedata_work;extern u32 sprite_resource_table[];
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(u32,s32,s32),sprite_draw_id_at(s32,s32,s32,s32,s32),sprite_draw_horizontal_strip_at(s32,s32,s32,s32,s32,s32),ui_counter_step_wrap_or_bounce(void*);
extern s32 sprite_get_width(s32);
void save_menu_draw_page_tabs(u8 arg){s32 id,sel,i,kind,next,kind2,draw,drawx,drawy,draww; s16 x,width;s32 x2;u16 selectedId;
sprite_set_active_resource(0x25);texture_bind_with_offsets(sprite_resource_table[0x250/4]+12,1,1);
id=20;if(!savedata_work.mode)id=18;
sprite_draw_id_at(id&65535,8,28,65535,-1);sprite_draw_id_at((id+1)&65535,8,196,65535,-1);
if(arg){sel=(savedata_work.selection/10)&255;sprite_draw_horizontal_strip_at(33,118,10,320,65535,-1);ui_counter_step_wrap_or_bounce(&savedata_work.pos);
if(savedata_work.active){next=savedata_work.timer+1;savedata_work.timer=next;if((next&255)>=12){savedata_work.active=0;savedata_work.timer=0;savedata_work.left=0;savedata_work.right=0;}}
kind=44;if(savedata_work.left==1){kind=savedata_work.mode==0?42:43;}
sprite_draw_id_at(kind&65535,(s16)(106-savedata_work.pos),12,65535,-1);
kind2=47;if(savedata_work.right==1){kind2=savedata_work.mode==0?45:46;}
sprite_draw_id_at(kind2&65535,(s16)(savedata_work.pos+452),12,65535,-1);
x=124;i=0;selectedId=sel+22;do{x2=(s16)(x+2);if(i==sel){width=sprite_get_width(selectedId)+2;drawx=x&65535;drawy=12;draww=width&65535;sprite_draw_horizontal_strip_at(61,drawx,drawy,draww,65535,-1);draw=49;if(!savedata_work.mode)draw=48;draw=draw&65535;drawy=14;drawx=x2;sprite_draw_id_at(draw,drawx,drawy,65535,-1);}else{draw=50;drawy=14;drawx=x2;sprite_draw_id_at(draw,drawx,drawy,65535,-1);}sprite_draw_id_at((i+22)&65535,(s16)(x+8),14,65535,-1);x+=32;i++;}while(i<10);}}