typedef struct {s32 active,x,y;} GridEntry;
typedef struct {u8 pad[4];u8 mode;u8 pad5[171];GridEntry entries[1];} GridState;
extern GridState grid_fade_mesh;
extern s32 grid_fade_quad_index(u8,u8);
#define SET(x,y) grid_fade_mesh.entries[grid_fade_quad_index(x,y)].active=1
void grid_fade_seed_quads(void){s32 i;
switch(grid_fade_mesh.mode){
case 0:SET(0,0);break;
case 1:SET(0,8);break;
case 2:SET(14,0);break;
case 3:SET(14,8);break;
case 4:SET(0,8);SET(7,8);SET(14,8);break;
case 5:for(i=0;i<8;i++){SET(7,i);}SET(5,8);SET(6,7);SET(6,8);SET(8,8);SET(8,7);SET(9,8);break;
}
}