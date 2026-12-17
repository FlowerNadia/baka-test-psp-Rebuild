typedef struct {u16 id;s16 x,y,w,active,adjust;} Item819;
typedef struct {u8 pad[0xc0];u8 *sheet;} Sheets819;
extern Sheets819 sprite_resource_table;extern u8 options_row_value_groups[];extern Item819 options_value_layouts[];
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_id_at(u16,s16,s16,s32,s32);
extern void sprite_draw_id_uv_offset_at(s32,s32,s32,s32,s32,s32);
extern void sprite_draw_horizontal_strip_at(u16,u16,u16,u16,s32,s32);
void options_draw_value_choices(s32 page,u8 selected,s32 unused,s16 x,s16 y,s32 color){
s32 group=options_row_value_groups[page&255],i,one,mask;Item819 *p;
sprite_set_active_resource(12);texture_bind_with_offsets(sprite_resource_table.sheet+12,0,0);
i=0;p=(Item819*)(group*48);one=1;mask=65535;p=(Item819*)((u32)p+(u32)options_value_layouts);
do{u16 id=p->id;if(id<80&&p->active==one){if(i==selected){s16 px=x+p->x;sprite_draw_horizontal_strip_at(14,(px+p->adjust)&65535,(y+p->y)&65535,p->w&65535,mask,color);
sprite_draw_id_uv_offset_at(p->id,0xc0000,px,(s16)(y+p->y),mask,color);
sprite_draw_id_at(62,(s16)(x+p->x-12),(s16)(y+p->y-2),mask,color);
}else{sprite_draw_id_at(id,(s16)(x+p->x),(s16)(y+p->y),mask,color);
sprite_draw_id_at(63,(s16)(x+p->x-12),(s16)(y+p->y-2),mask,color);}}
i++;p++;}while(i<4);
}