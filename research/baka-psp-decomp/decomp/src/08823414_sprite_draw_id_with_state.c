typedef struct {s32 a;u32 b;s16 x,y,z,pad;} State;
typedef struct {u32 a,b;} Pair; typedef struct {void*a;Pair*entries;u32*indices;u32 count;} Table;
extern Table sprite_resource_table[];extern s32 sprite_active_resource;extern Pair sprite_stretch_descriptor;extern State sprite_draw_state;
extern void draw_textured_tile(State*,Pair*,s32,s32);extern void sprite_set_pos_color(s16,s16,s32,s32);
extern u8 system_save_live[];extern void libc_copy_bytes(void*,void*,s32);extern s32 character_unlock_requirements_met(u8,void*);
void sprite_draw_id_with_state(u16 a,State*out){Table*t=&sprite_resource_table[sprite_active_resource];if(a<t->count){out->a=t->indices[a];draw_textured_tile(out,&sprite_resource_table[sprite_active_resource].entries[a],0,0);}}
void sprite_prepare_width(u16 a,u16 b){Table*t=&sprite_resource_table[sprite_active_resource];if(a<t->count){*(u64*)&sprite_stretch_descriptor=*(u64*)&t->entries[a];((u16*)&sprite_stretch_descriptor)[0]=b;((u16*)&sprite_stretch_descriptor)[2]=b;}}
s32 character_mark_clear_and_find_unlock(u8 a){u8 old[9];s32 i;libc_copy_bytes(old,system_save_live+0x15D8,9);system_save_live[0x15D8+a]=1;for(i=0;i<9;i++){u8 n=i;s32 x=character_unlock_requirements_met(n,old);if(x!=character_unlock_requirements_met(n,system_save_live+0x15D8))return n;}return 255;}
void sprite_draw_custom_dimensions_at(u16 a,Pair*p,s16 x,s16 y,s32 b,s32 c){Table*t=&sprite_resource_table[sprite_active_resource];if(a<t->count){sprite_draw_state.a=t->indices[a];sprite_set_pos_color(x,y,b,c);draw_textured_tile(&sprite_draw_state,p,0,0);}}