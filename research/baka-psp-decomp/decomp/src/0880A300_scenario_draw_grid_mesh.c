typedef struct {u8 pad[7];u8 alpha;u8 q[4];s16 value;u8 r[2];} Rec;
extern u8 D_08963404[];
extern void render_prepare_untextured_2d(void),render_draw_indexed_strip_direct_alt(void*,void*,s32,s32),sceKernelDcacheWritebackRange(void*,s32);
void scenario_draw_grid_mesh(Rec *a,u16 b,s32 c){s32 i,k;if(b){if(b!=255){for(i=0;i<682;i++)a[i].alpha=(a[i].alpha*b)/255;}for(i=0;i<682;i++)a[i].value=c;render_prepare_untextured_2d();sceKernelDcacheWritebackRange(a,10912);for(k=0;k<20;k++)render_draw_indexed_strip_direct_alt(a,D_08963404+k*124,682,62);}}