extern s32 sprite_set_active_resource(s32,s32,s32);
extern s32 sprite_draw_id_at(s32,s16,s16,s32,s32);
extern s32 texture_bind_with_offsets(s32,s32,s32);
extern s32 board_minimap_draw_contents(void*,s16,s16,s32);
extern s32 sprite_resource_table,D_FFFFFF;
#define F(p,o) (*(s32*)((u8*)(p)+(o)))
void board_info_panel_draw_map(void*p,s16 x,s16 y,s32 color){s16 a,b;s32 c,lo,hi;
a=*(s16*)((u8*)p+6);if(a>0){b=*(s16*)((u8*)p+8);if(b>0){lo=color&(s32)&D_FFFFFF;hi=(s16)((s32)(a*b)/255)<<24;c=hi|lo;sprite_set_active_resource(55,lo,hi);texture_bind_with_offsets(F(&sprite_resource_table,880)+12,0,0);board_minimap_draw_contents(p,(s16)(x+4),(s16)(y+22),c);sprite_draw_id_at(21,(s16)(x+46),(s16)(y+112),65535,c);}}}