typedef struct Entry817{u16 id;s16 x,y,pad,mode,tail;}Entry817;
extern Entry817 options_value_layouts[5][4];extern u8 options_row_value_groups[];extern u8 options_scene_state[];extern s32 sprite_resource_table[];
void sprite_set_active_resource(s32),texture_bind_with_offsets(s32,s32,s32),sprite_draw_id_uv_offset_at(u16,s32,s32,s32,u16,s32);
void options_draw_level_meter(u8 arg0,u8 arg1,u8 arg2,s16 arg3,s16 arg4,s32 color){
s32 sp0,sp4,sp8,spC,sp10;s32 style,i,selected;u8 group;Entry817*e,*last;s32 sy,xx,yy,ybase,ycopy;u16 mask;
selected=arg0;spC=arg1;sp0=arg2;sp8=arg3;sp4=arg4;style=0;mask=65535;
if(selected==options_scene_state[0xb2])style=0xc0000;group=options_row_value_groups[selected];selected=0;sprite_set_active_resource(12);texture_bind_with_offsets(sprite_resource_table[0xc0/4]+12,0,0);
sp10=group*48;ybase=sp4;i=0;e=(Entry817*)(sp10+(u32)options_value_layouts);
do{if(e->id<80){if(e->mode==0)sprite_draw_id_uv_offset_at(e->id,style,(s16)(sp8+e->x),(s16)(ybase+e->y),mask,color);else selected=i&255;}i++;e++;}while(i<4);
ycopy=ybase;ybase=0;last=(Entry817*)(sp10+selected*12+(u32)options_value_layouts);selected=(s16)(sp8+last->x);sy=(s16)(ycopy+last->y);
i=0;xx=selected;if(i<sp0){yy=(s16)sy;do{sprite_draw_id_uv_offset_at(54,ybase,(s16)xx,yy,mask,color);xx=(s16)(xx+14);i++;}while(i<sp0);}
if(spC){i=0;if(i<sp0){do{if(i<spC)sprite_draw_id_uv_offset_at(last->id,ybase,selected,sy,mask,color);selected=(s16)(selected+14);i++;}while(i<sp0);}}
}