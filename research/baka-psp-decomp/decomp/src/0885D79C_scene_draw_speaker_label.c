extern u8 board_reaction_state[];extern u8 *sprite_resource_table[];
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(void*,s32,s32),scene_draw_glyph_run(s16,s32,s32,s32,s32);
void scene_draw_speaker_label(s32 arg0,s32 a){s32 y; s16 x; s32 n;u8 count; s32 kind=arg0&255;
if(kind!=0&&kind!=5)return;{u8 *p=board_reaction_state;
if(kind==0){n=p[16];if(n){x=(6-n)*7+402;y=144;count=n;sprite_set_active_resource(63);texture_bind_with_offsets(sprite_resource_table[252]+12,0,0);goto done;}}
else {n=p[17];if(n){x=(6-n)*7+4;y=248;count=n;sprite_set_active_resource(64);texture_bind_with_offsets(sprite_resource_table[256]+12,0,0);
done:scene_draw_glyph_run(x,y,count,0,a);}}
}}