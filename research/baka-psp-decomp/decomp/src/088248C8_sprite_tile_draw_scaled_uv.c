typedef struct {u16 x,y,w,h;} Rect48;
typedef struct __attribute__((packed)) {u64 word;} Unaligned48;
typedef struct {s32 a;Rect48*rect;s32 b;u32 count;} Table48;
typedef struct {Rect48 rect;s32 texture,something;s16 x,y;s32 z;} Draw48;
extern Table48 sprite_resource_table[];extern Draw48 sprite_tile_scratch;extern s32 sprite_active_resource;
extern void draw_textured_tile(void*,Rect48*,u8,u8);
static inline void emit48(void *t,Rect48 *r,u8 a,u8 b){draw_textured_tile(t,r,a,b);}
void sprite_tile_draw_scaled_uv(u16 i,s32 texture,u16 a,u16 b,f32 scale){s32 w,h,x,y;Draw48*p;Table48*t=&sprite_resource_table[sprite_active_resource];if(i<t->count){((Unaligned48*)&sprite_tile_scratch)->word=*(u64*)&t->rect[i];p=&sprite_tile_scratch;w=p->rect.w;h=p->rect.h;p->rect.w=(s32)((f32)w*scale);p->rect.h=(s32)((f32)h*scale);p->texture=texture;p->x+=((w-p->rect.w)>>1);p->y+=((h-p->rect.h)>>1);emit48(&p->texture,&p->rect,a,b);}}