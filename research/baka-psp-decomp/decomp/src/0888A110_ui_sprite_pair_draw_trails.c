extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),sprite_trail_scale_alpha(s16,s32,u32*),sprite_draw_id_at(s32,s16,s16,u16,u32);
extern u8 *sprite_resource_table;extern s16 ui_sprite_pair_trails[2][8];extern u8 D_FFFFFF;
void ui_sprite_pair_draw_trails(u8 mode,s16 x,s16 y,u32 color,s16 width){
 u32 a,alpha,c; s32 right,i,index,valid;u16 maximum;u32 mask; s16 *base;
 index=mode;valid=index<2;maximum=65535;mask=(u32)&D_FFFFFF;c=color&mask;right=x+width;
 if(!valid)index=0;
 base=ui_sprite_pair_trails[index];
 alpha=(color&0xff000000)>>24;
 sprite_set_active_resource(0);texture_bind_with_offsets(sprite_resource_table+12,1,1);
 for(i=1;i<8;i+=3){if(base[i]){a=alpha;sprite_trail_scale_alpha(base[i],160,&a);sprite_draw_id_at(21,x-(base[i]>>3),y,maximum,a|c);}}
 sprite_draw_id_at(21,x,y,maximum,color);
 for(i=1;i<8;i+=3){if(base[i]){a=alpha;sprite_trail_scale_alpha(base[i],160,&a);sprite_draw_id_at(22,right+(base[i]>>3),y,maximum,a|c);}}
 sprite_draw_id_at(22,right,y,maximum,color);
}