typedef struct {u8 pad[0x43D];u8 enabled;u8 p[2];f32 alpha;f32 values[9];u8 gap[0x48C-0x468];u8 flags[9];} S;
extern S dialogue_script_state;extern u8 D_089575F0[],D_08957630[];extern s32 sprite_resource_table[];
extern void render_set_vertex_depth(s32);extern void sprite_set_active_resource(s32);extern void texture_bind_with_offsets(s32,s32,s32);extern void angle_add_wrap_pi_forward(void*,f32);extern void quad_draw_z_rotated_scaled(void*,void*,void*,s32,f32,f32);
void dialogue_draw_stagger_columns(s32 a){f32 pos[4];pos[0]=0;pos[1]=0;pos[2]=0;S*g=&dialogue_script_state;pos[3]=0;s32 total=0; s32 i; S*p;
if(g->enabled){for(i=0;i<9;i++)total+=((S*)(i+(u32)g))->flags[0];
if(total){render_set_vertex_depth(a&65535);sprite_set_active_resource(9);texture_bind_with_offsets(sprite_resource_table[36]+12,1,1);angle_add_wrap_pi_forward(&g->alpha,0.06f);
u8*d1=D_08957630;u8*d2=D_089575F0;pos[0]=22.0f;
for(i=0,p=g;i<9;i++,p=(S*)((u8*)p+4)){if(((S*)(i+(u32)g))->flags[0]){pos[1]=24.0f;for(total=0;total<5;total++){quad_draw_z_rotated_scaled(d1,d2,pos,0,g->alpha,p->values[0]);pos[1]+=56.0f;}}pos[0]+=56.0f;}
}}}