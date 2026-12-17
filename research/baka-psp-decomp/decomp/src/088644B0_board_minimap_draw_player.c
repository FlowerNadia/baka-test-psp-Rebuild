typedef struct {u32 a;u8 b[4];u32 c,d,e;float x,y;u32 f,g,h;} Resource;
typedef union {u64 all;struct {u32 a,b;} s;} SizePair;
typedef struct {void *res;u32 color;s16 x,y;u16 z;} Draw;
extern u8 board_player_table[],D_00A200C6[];
extern s16 D_0893ECC8[][2];
extern u8 D_0893ECD8[];
extern u64 D_0893ECE0;
extern Resource *items_get_or_default(void*,u8);
extern void draw_textured_tile(Draw*,SizePair*,s32,s32);
void board_minimap_draw_player(s32 unused,u8 id,s16 x,s16 y,u32 color){
Resource r;SizePair size;Draw d;s32 mode;u16 zero;
r=*items_get_or_default(board_player_table,id);
size.all=D_0893ECE0;
d.res=D_00A200C6+id*6;
d.x=x+D_0893ECC8[r.b[3]][0];
d.y=y+D_0893ECC8[r.b[3]][1];
d.z=65535;d.color=color;
mode=D_0893ECD8[r.b[3]];zero=0;mode&=255;draw_textured_tile(&d,&size,mode,zero);
}