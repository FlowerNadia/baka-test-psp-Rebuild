typedef struct {u8 a,b,id,d,index,e;} Obj;
typedef struct {u16 w,h,sw,sh;u32 image,color;s16 x,y;u16 z,pad;} Draw;
extern Draw text_block_tile_params;
typedef struct {u16 a,b,c,d;} Entry;
typedef struct {Entry entries[8];u16 w,h;} Resource;
extern Resource *exam_subject_record(u8);
static inline void pos(Draw*d,s16 x,s16 y,u16 z){d->x=x;d->y=y;d->z=z;}
static inline void dims(Draw*d,u16 w,u16 h,u16 sw,u16 sh){d->w=w;d->h=h;d->sw=sw;d->sh=sh;}
extern void board_map_anim_advance(Obj*);
extern void draw_textured_tile(void*,void*,s32,s32);
void board_map_anim_draw(Obj *o,s16 x,s16 y,u32 color,f32 scale){
 Resource *p=exam_subject_record(o->id);
 Entry *q;
 u16 w,h,sw,sh;
 pos(&text_block_tile_params,x,y,65535);
 q=&p->entries[o->index];
 text_block_tile_params.image=q->a|(q->b<<16);
 text_block_tile_params.color=color;
 w=p->w;h=p->h;
 sw=(s32)(w*scale);sh=(s32)(h*scale);
 dims(&text_block_tile_params,w,h,sw,sh);
 draw_textured_tile(&text_block_tile_params.image,&text_block_tile_params,0,0);
 if(o->b)board_map_anim_advance(o);
}