s32 grid_fade_quad_index(u8,u8);
typedef struct { s32 a,b,c; } Cell;
typedef struct { u8 pad[4]; u8 mode; u8 pad2[0xAB]; Cell cells[135]; } Grid;
extern Grid grid_fade_mesh;
void grid_fade_activate_neighbors(s32 x,s32 y) {
 Grid *g=&grid_fade_mesh;
 switch(g->mode) {
case 0:
if(x<14) ((Grid *)(grid_fade_quad_index((u8)(x+1),(u8)(y)) * 12 + (u32)g))->cells[0].a=1;
if(y<8) ((Grid *)(grid_fade_quad_index((u8)(x),(u8)(y+1)) * 12 + (u32)g))->cells[0].a=1;
break;
case 1:
if(x<14) ((Grid *)(grid_fade_quad_index((u8)(x+1),(u8)(y)) * 12 + (u32)g))->cells[0].a=1;
if(y>0) ((Grid *)(grid_fade_quad_index((u8)(x),(u8)(y-1)) * 12 + (u32)g))->cells[0].a=1;
break;
case 2:
if(x>0) ((Grid *)(grid_fade_quad_index((u8)(x-1),(u8)(y)) * 12 + (u32)g))->cells[0].a=1;
if(y<8) ((Grid *)(grid_fade_quad_index((u8)(x),(u8)(y+1)) * 12 + (u32)g))->cells[0].a=1;
break;
case 3:
if(x>0) ((Grid *)(grid_fade_quad_index((u8)(x-1),(u8)(y)) * 12 + (u32)g))->cells[0].a=1;
if(y>0) ((Grid *)(grid_fade_quad_index((u8)(x),(u8)(y-1)) * 12 + (u32)g))->cells[0].a=1;
break;
case 4:
if(x>0) ((Grid *)(grid_fade_quad_index((u8)(x-1),(u8)(y)) * 12 + (u32)g))->cells[0].a=1;
if(x<14) ((Grid *)(grid_fade_quad_index((u8)(x+1),(u8)(y)) * 12 + (u32)g))->cells[0].a=1;
if(y>0) ((Grid *)(grid_fade_quad_index((u8)(x),(u8)(y-1)) * 12 + (u32)g))->cells[0].a=1;
if(y<8) ((Grid *)(grid_fade_quad_index((u8)(x),(u8)(y+1)) * 12 + (u32)g))->cells[0].a=1;
break;
case 5:
if(x>0) ((Grid *)(grid_fade_quad_index((u8)(x-1),(u8)(y)) * 12 + (u32)g))->cells[0].a=1;
if(x<14) ((Grid *)(grid_fade_quad_index((u8)(x+1),(u8)(y)) * 12 + (u32)g))->cells[0].a=1;
if(y>0) ((Grid *)(grid_fade_quad_index((u8)(x),(u8)(y-1)) * 12 + (u32)g))->cells[0].a=1;
if(y<8) ((Grid *)(grid_fade_quad_index((u8)(x),(u8)(y+1)) * 12 + (u32)g))->cells[0].a=1;
break;
}}
