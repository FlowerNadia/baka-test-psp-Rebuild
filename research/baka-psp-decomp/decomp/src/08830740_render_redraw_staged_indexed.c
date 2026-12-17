extern void submit_vertex_batch(s32,s32,s32,s32,s32,s32);
void render_submit_triangle_fan(s32 a,s32 b){submit_vertex_batch(a,0,b,b,5,0);}
void render_submit_sprite_pair(s32 a){submit_vertex_batch(a,0,2,2,6,0);}
void render_submit_line_strip(s32 a,s32 b){submit_vertex_batch(a,0,b,b,2,0);}
extern s32 sceKernelDcacheWritebackRange(void *,s32);
extern void gum_draw_array(s32,s32,s32,void *,void *);
extern u8 D_0009C400[];extern s32 render_vertex_state[16];extern u8 render_vertex_banks[];
void render_redraw_staged_indexed(void *a,s32 b,s32 c){u8 *p;s32 f;if(sceKernelDcacheWritebackRange(a,b*2)>=0){p=(render_vertex_state[0]*(s32)D_0009C400+render_vertex_state[1]*4)+render_vertex_banks;if(sceKernelDcacheWritebackRange(p,render_vertex_state[2])>=0){f=render_vertex_state[4]|0x1000;render_vertex_state[4]=f;gum_draw_array(c,f,b,a,p);}}}