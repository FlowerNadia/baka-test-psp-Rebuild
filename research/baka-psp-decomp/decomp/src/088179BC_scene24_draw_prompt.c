typedef struct {u8 a,b,choice,kind,active,pad[2],id;s16 alpha,beta;} Ui;
typedef struct {u8 pad[0x6f0];u8 *a;u8 gap[12];u8 *b;} Res;
extern Ui D_0896ABF0;extern Res sprite_resource_table;extern void (*D_08957E88[])(void);
extern void blc_entry_draw_at(u8,s32,s32,s32,s32,s32,s32),sprite_set_active_resource(s32),sprite_draw_id_at(s32,s32,s32,s32,s32),sprite_draw_nine_slice(s32,s32,s32,s32,s32,s32),render_set_vertex_depth(s32),texture_bind_with_offsets(void*,s32,s32);
void scene24_draw_prompt(void){s32 a,b;
if(D_0896ABF0.active){
render_set_vertex_depth(2);sprite_set_active_resource(0x6f);texture_bind_with_offsets(sprite_resource_table.a+12,1,1);
sprite_draw_id_at(0,0,0,65535,-1);
render_set_vertex_depth(6);sprite_set_active_resource(0x70);texture_bind_with_offsets(sprite_resource_table.b+12,1,1);
if(D_0896ABF0.alpha){
a=(D_0896ABF0.alpha<<24)|0xffffff;D_08957E88[D_0896ABF0.kind]();
b=(D_0896ABF0.beta<<24)|0xffffff;
sprite_draw_nine_slice(8,160,32,148,204,a);sprite_draw_id_at(0,156,212,65535,a);
if(D_0896ABF0.choice){sprite_draw_id_at(6,258,228,65535,b);sprite_draw_id_at(5,258,228,65535,a);sprite_draw_id_at(4,170,228,65535,a);}
else{sprite_draw_id_at(3,170,228,65535,b);sprite_draw_id_at(2,170,228,65535,a);sprite_draw_id_at(7,258,228,65535,a);}
}
sprite_draw_id_at(1,214,180,65535,-1);render_set_vertex_depth(7);blc_entry_draw_at(D_0896ABF0.id,180,64,65535,-1,0,0);
}}