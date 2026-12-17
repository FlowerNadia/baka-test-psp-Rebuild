typedef struct{u8 pad[6];u8 mode,p7,v8,v9,pA[3],vD,vE,vF,count0,count1;u16 id;u8 p14[0x30];u8*src;u8*dst;} State;
typedef struct{u32 handle,x,y,z;} Entry;
extern State board_reaction_state;extern u8*asset_shared_scratch;extern u8 D_18000[];extern Entry sprite_resource_table[];
extern void texture_upload_region(u32,void*);extern void font_render_to_texture(void*,u32,s32,s32,void*,s32,s32,s32);
extern s32 label_copy_glyphs(void*,void*,s32,s32);extern s32 resource_get_slice_ptr(s32);extern void memset(void*,s32,s32);extern void sceKernelDcacheWritebackRange(void*,s32);
static inline void decode_resource(u8*data){u8*c;u32 n;void*dst;u32 h;
if(board_reaction_state.mode==2){c=&board_reaction_state.count1;board_reaction_state.id=64;board_reaction_state.dst=asset_shared_scratch+0x2000;board_reaction_state.v9=board_reaction_state.vF;}
else{c=&board_reaction_state.count0;board_reaction_state.id=63;board_reaction_state.dst=asset_shared_scratch;board_reaction_state.v8=board_reaction_state.vF;}
board_reaction_state.vD=0;board_reaction_state.vE=1;board_reaction_state.src+=4;n=label_copy_glyphs(board_reaction_state.src,data,7,0)&255;*c=n;board_reaction_state.src+=n*2;
memset(board_reaction_state.dst,0,0x2000);dst=board_reaction_state.dst;h=sprite_resource_table[board_reaction_state.id].handle;
font_render_to_texture(data,h,0,0,dst,resource_get_slice_ptr(9),14,0);sceKernelDcacheWritebackRange(board_reaction_state.dst,0x2000);
texture_upload_region(sprite_resource_table[board_reaction_state.id].handle,board_reaction_state.dst);board_reaction_state.src+=2;}
void render_seven_glyph_label_slot(void){decode_resource(asset_shared_scratch+(u32)D_18000);}
