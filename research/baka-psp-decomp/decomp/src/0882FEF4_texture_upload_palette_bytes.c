typedef struct {u8 pad[32];s32 data;u16 kind;u8 gap[6];s32 flags;} Tex;
extern s32 texture_ram_address(s32);
extern void libc_copy_bytes(s32,s32,s32),sceKernelDcacheWritebackRange(s32,s32);
extern s32 texture_slot_upload(s32,s32,s32);
s32 texture_upload_ram_bytes(s32 a,s32 b,s32 c){s32 p=texture_ram_address(a);if(c!=p){libc_copy_bytes(p,c,b);sceKernelDcacheWritebackRange(p,b);}return p;}
void texture_upload_palette_bytes(Tex*a,s32 b,s32 c){s32 f=a->flags;s32 p=a->data;if(f&2){texture_slot_upload(p,c,b);return;}texture_upload_ram_bytes(p,c,b);}
void texture_upload_palette(Tex*a,s32 b){s32 n=64;if(a->kind==32)n=1024;texture_upload_palette_bytes(a,b,n);}
typedef struct {u16 w,h;s32 data;s16 x,y;} Sprite;
typedef struct {u8 pad[12];u16 value;} Global;extern Global render_vertex_state;
extern void gu_set_texture_map_mode(s32,s32,s32),gu_set_all_material_colors(s32),gu_set_sprite_dimensions(u16,u16,u16,u16),gu_draw_sprite(s16,s16,u16,u16,u16,s32,s32);
void draw_textured_tile(Sprite*a,u16*b,u8 c,u8 d){gu_set_texture_map_mode(0,0,0);gu_set_all_material_colors(a->data);gu_set_sprite_dimensions(b[0],b[1],b[2],b[3]);gu_draw_sprite(a->x,a->y,render_vertex_state.value,a->w,a->h,c,d);}