/* identical to render_draw_indexed_strip_direct (matched), with its names changed by decompdecomp */
extern s32 render_vertex_state[16];
extern void submit_vertex_batch(s32,s32,s32,s32,s32,s32);
void render_draw_indexed_strip_direct_alt(s32 a,s32 b,s32 c,s32 d){render_vertex_state[4]=0x80111e;submit_vertex_batch(a,b,c,d,4,1);}
void render_draw_2d_triangle_strip(s32 a,s32 b){render_vertex_state[4]=0x80011e;submit_vertex_batch(a,0,b,b,4,0);}
void render_draw_2d_triangle_fan(s32 a,s32 b){render_vertex_state[4]=0x80011e;submit_vertex_batch(a,0,b,b,5,0);}
void render_submit_triangle_strip(s32 a,s32 b){submit_vertex_batch(a,0,b,b,4,0);}