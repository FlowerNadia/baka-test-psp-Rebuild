typedef struct {u16 a,b,height,d;} Item;
typedef struct {u32 a;Item *items;u32 *images;u32 count;} Table;
typedef struct {u32 image,flags;s16 x,y;u32 pad;} Draw;
extern Table sprite_resource_table[];extern Draw sprite_draw_state;extern s32 sprite_active_resource;extern u32 sprite_stretch_descriptor;
extern void sprite_prepare_y_advance(s32,s32),sprite_prepare_advances(s32,s32,s32),draw_textured_tile(void*,void*,s32,s32);
static __inline__ Table* emit(u16 index){Table*t=&sprite_resource_table[sprite_active_resource];if(index<t->count){sprite_draw_state.image=t->images[index];draw_textured_tile(&sprite_draw_state,&sprite_stretch_descriptor,0,0);t=&sprite_resource_table[sprite_active_resource];}return t;}
static __inline__ Table* finish(u16 index,s32 sum){Table*t=&sprite_resource_table[sprite_active_resource];sprite_draw_state.x=sum;if(index<t->count){sprite_draw_state.image=t->images[index];draw_textured_tile(&sprite_draw_state,&sprite_stretch_descriptor,0,0);t=&sprite_resource_table[sprite_active_resource];}return t;}
void sprite_draw_resized_strip(u16 a,u16 b,u16 c){sprite_prepare_y_advance(a,c);Table*t=emit(a);sprite_draw_state.x+=t->items[a].height;a++;sprite_prepare_advances(a,b,c);emit(a);a++;sprite_prepare_y_advance(a,c);finish(a,sprite_draw_state.x+b);}