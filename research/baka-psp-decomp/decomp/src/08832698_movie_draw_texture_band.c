typedef struct {u8 p[12];s32 off;u16 format;u8 q[10];u16 w,h;u8 r[16];} Rec326;
extern Rec326 movie_texture_bands[];
typedef struct {s32 color;u8 p[152];s32 base;} Glob326;
extern Glob326 movie_playback_state;
void gu_flush_texture_cache(void);void gu_set_texture_mode(s32,s32,s32,s32);
void gu_set_texture_image(s32,u16,u16,u16,s32);
void gu_set_sprite_dimensions(s32,u16,s32,u16);
void gu_draw_sprite(s32,s32,s32,s32,s32,s32,s32);
void movie_draw_texture_band(u16 id,u16 y){u16 u=0;s16 x=0;s32 i;Rec326*p;
gu_flush_texture_cache();gu_set_texture_mode(3,0,0,0);p=&movie_texture_bands[id];
gu_set_texture_image(0,p->w,p->h,p->format,movie_playback_state.base+p->off);
gu_set_sprite_dimensions(64,p->h,64,p->h);
i=0;do{gu_draw_sprite(x,y,movie_playback_state.color,u,0,0,0);u+=64;x+=64;i++;}while(i<7);
gu_set_sprite_dimensions(32,p->h,32,p->h);gu_draw_sprite(x,y,movie_playback_state.color,u,0,0,0);}