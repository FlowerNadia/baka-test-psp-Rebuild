typedef struct { s32 a; u32 b; s16 x,y,z,pad; } State;
typedef struct {u32 a,b;} Pair;
typedef struct {void*a;Pair*entries;void*c;u32 count;} Table;
extern State sprite_draw_state;extern Table sprite_resource_table[];extern s32 sprite_active_resource,sprite_previous_resource;extern Pair sprite_stretch_descriptor;
extern void texture_bind_with_offsets(void*,s32,s32);
void sprite_set_pos_color(s16 a,s16 b,s32 c,s32 d){sprite_draw_state.b=d;sprite_draw_state.x=a;sprite_draw_state.y=b;sprite_draw_state.z=c;sprite_draw_state.pad=0;}
void sprite_set_pos_alpha_rgb(s16 a,s16 b,s32 c,s32 d,s32 e){((u8*)&sprite_draw_state)[7]=d;sprite_draw_state.b=(sprite_draw_state.b&0xff000000)|(e&0xffffff);sprite_draw_state.x=a;sprite_draw_state.y=b;sprite_draw_state.z=c;sprite_draw_state.pad=0;}
s32 sprite_restore_previous_resource(u8 a){if(a)texture_bind_with_offsets((char*)sprite_resource_table[sprite_previous_resource].a+12,1,1);return sprite_active_resource=sprite_previous_resource;}
void sprite_prepare_y_advance(u16 a,u16 b){Table*t=&sprite_resource_table[sprite_active_resource];if(a<t->count){*(u64*)&sprite_stretch_descriptor=*(u64*)&t->entries[a];((u16*)&sprite_stretch_descriptor)[3]=b;}}
