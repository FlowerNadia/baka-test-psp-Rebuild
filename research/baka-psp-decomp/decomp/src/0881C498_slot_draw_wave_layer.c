typedef struct {u32 pad[4];u32 vals[3];u32 color;u32 rest[24];} Row;
typedef struct {u8 pad[36];} S36;
extern Row D_0896AC30[];
extern S36 D_08958030[7][2];
extern void texture_bind_direct(void *,s32,s32);
extern void scenario_draw_wave_strips(u8,u32,s16,s16);

void slot_draw_wave_layer(u8 id,u8 side,u32 alpha,s16 x,s16 y){
    u32 color=D_0896AC30[id].color?D_0896AC30[id].color:0x00FFFFFF;
    color=(alpha<<24)|color;
    D_0896AC30[id].vals[side]=alpha;
    texture_bind_direct(&D_08958030[id][side],1,1);
    scenario_draw_wave_strips(id,color,x,y);
}
