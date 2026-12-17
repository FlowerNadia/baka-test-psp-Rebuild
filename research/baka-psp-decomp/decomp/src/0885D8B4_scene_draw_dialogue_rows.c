extern u8 board_reaction_state[];
extern u32 sprite_resource_table[];
extern void sprite_set_active_resource(s32),texture_bind_with_offsets(u32,s32,s32),scene_draw_glyph_run(s32,s16,s32,s32,s32);
void scene_draw_dialogue_rows(s32 modeArg,s32 arg){
s32 disabled,tmp; s32 x; s16 y; s32 offset,i,n; u32 step; s32 flags; u8 *state; u32 *data; u8 mode=modeArg;
if(mode==0||mode==5){
state=board_reaction_state;data=sprite_resource_table;disabled=0;x=0;y=0;flags=state[6];step=0xE0000;
if(mode==0){
tmp=1;
if(flags&1)tmp=0;
disabled=tmp;
x=186;y=84;
sprite_set_active_resource(63);
texture_bind_with_offsets(data[252]+12,0,0);
}else{
disabled=(flags&2)==0;
x=170;y=188;
sprite_set_active_resource(64);
texture_bind_with_offsets(data[256]+12,0,0);
}
offset=0xE0000;
if(disabled){
i=1;n=10;i=0;for(;i<2;i++){scene_draw_glyph_run(x,y,n,offset,arg);y+=20;offset+=step;}
}else{
for(i=0;i<state[14];){
i++;n=10;
if(i>=state[14])n=state[13]&255;
scene_draw_glyph_run(x,y,n,offset,arg);y+=20;offset+=step;
}
}
}
}