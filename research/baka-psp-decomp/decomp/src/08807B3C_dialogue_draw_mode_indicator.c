typedef struct{u8 p[0x4c];u16 a,id;u8 q[0x260];s16 alpha;u8 r[0x9a6];s16 x,y;} State7;
typedef struct{s16 x,y;} Pos7;
extern State7 dialogue_script_state;extern u8 system_save_live[],scenario_modes[],D_00FFFFFF;extern Pos7 D_089309A4[],D_089309B0[];extern s32 sprite_resource_table[];
void sprite_set_active_resource(s32);void sprite_anim_step_counter(u8);void sprite_anim_draw_at(u8,s16,s16,u16,s32);void texture_bind_with_offsets(s32,s32,s32);
void dialogue_draw_mode_indicator(void){State7*p=&dialogue_script_state;if(p->a||p->id||system_save_live[0x15ff]){s32 color=0;s16 x=0,y=0;Pos7*table;u16 z;
sprite_set_active_resource(6);u8 flag=scenario_modes[3];table=D_089309B0;u16 id=p->id;z=65535;
if(!flag){sprite_anim_step_counter(id);sprite_anim_step_counter(p->id+4);}
color=(p->alpha<<24)|(s32)&D_00FFFFFF;x=p->x+D_089309A4[p->id].x;y=p->y+D_089309A4[p->id].y;
sprite_set_active_resource(6);texture_bind_with_offsets(sprite_resource_table[24]+12,1,1);
Pos7*q=(Pos7*)((u32)p->id*4+(u32)table);if(q->x!=-1)sprite_anim_draw_at(p->id+4,p->x+q->x,p->y+q->y,z,color);
sprite_anim_draw_at(p->id,x,y,z,color);}}