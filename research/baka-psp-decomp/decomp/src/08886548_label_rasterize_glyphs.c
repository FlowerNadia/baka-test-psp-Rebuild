typedef struct {u8 active,count;u16 pad;s16 w,h;u16 x,y;u32 p;void*a;u8*items;u8 state;} T86548;
extern struct {void*p;void(*load)(u16,s32,void*,u8,s32);} font_dispatch;
extern struct {u8 p[16];u8 mode;} text_grid_state;
extern s32 font18_bitmap_base;
extern void text_capture_append_glyph(u16);
extern void text_capture_next_row(void);
extern s16 label_compute_spacing(u8,u8,u8,s32);
u16 label_rasterize_glyphs(u16*ids,u8 bank,T86548*t){
 u8 n=0;
 if(!t || !t->items || !t->a)return 0;
 if(!ids){t->active=0;t->count=0;t->w=0;t->h=0;t->state=255;return 0;}
 while(*ids!=65535){
 if(text_grid_state.mode==1)text_capture_append_glyph(*ids);
 font_dispatch.load(*ids++,font18_bitmap_base,t->items+n*9,bank,512);
 n++;
 }
 t->active=1;t->count=n;
 t->w=label_compute_spacing(t->x,t->y,n,0);
 t->h=label_compute_spacing(t->x,t->y,n,1);
 if(text_grid_state.mode==1)text_capture_next_row();
 return n+1;
 }
