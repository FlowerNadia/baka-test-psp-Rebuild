typedef struct {u16 w,h,w2,h2;u32 uv,color;s16 x,y;u16 z,pad;} Tile;
extern Tile text_block_tile_params;
extern void draw_textured_tile(void*,void*,int,int);
static inline void setpos(Tile *p,s16 x,s16 y,u16 z){p->x=x;p->y=y;p->z=z;}
static inline void setsize1(Tile *p,u16 w,u16 h){p->w=w;p->h=h;}
static inline void setsize2(Tile *p,u16 w,u16 h){p->w2=w;p->h2=h;}
static inline void setuv(Tile *p,u32 uv,u32 color){p->uv=uv;p->color=color;}
void text_block_draw_tile_grid(void *ctx,u8 cols,u8 rows,u16 w,u16 h,s16 x,s16 y,u32 uv,u32 color){
 s16 xpos=x;
 u32 u=uv&65535; u32 initialV=(uv&0xffff0000)>>16; u32 v; s16 yy; int i=0,j;
 for(;i<cols;i++){
 yy=y;j=0;v=initialV;
 for(;j<rows;j++){
 setpos(&text_block_tile_params,xpos,yy,65535);
 setsize1(&text_block_tile_params,w,h);setsize2(&text_block_tile_params,w,h);
 setuv(&text_block_tile_params,u|(v<<16),color);
 draw_textured_tile(&text_block_tile_params.uv,&text_block_tile_params,0,0);
 yy=(s16)(yy+*(s16*)((char*)ctx+0x296));v+=h;
 }
 xpos=(s16)(xpos+*(s16*)((char*)ctx+0x294));u+=w;
 }
}