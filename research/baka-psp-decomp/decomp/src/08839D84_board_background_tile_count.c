typedef struct {s16 x,y;} Pair;
extern Pair board_background_grid_sizes[];
extern u8 board_texture_entries[];
typedef struct __attribute__((packed)) {s32 v;} Packed;
extern void texture_bind_with_offsets(void*,s32,s32);
extern void texture_upload_region(void*,s32);
extern void texture_upload_palette(void*,s32);
s32 board_background_grid_size(s32 a){a&=65535; return ((Packed*)&board_background_grid_sizes[a])->v;}
s32 board_background_tile_count(s32 a){s32 n;Pair*p; a&=65535;p=&board_background_grid_sizes[a]; n=(p->x*p->y)&255;if(n>=21)n=20;return n;}
void board_bind_texture_entry(s32 a){a&=65535;texture_bind_with_offsets(board_texture_entries+12+a*48,1,1);}
void texture_entry_upload(s32 a,s32 b,s32 c){u8*p; a&=65535;p=board_texture_entries+a*48;texture_upload_region(p,b);texture_upload_palette(p,c);}
