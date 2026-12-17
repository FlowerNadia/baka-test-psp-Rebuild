extern s16 ui_sprite_pair_trails[2][8];extern void sprite_trail_reset_at_limit(s16*,s16,u8);
void ui_sprite_pair_reset_finished_trail(u8 a){s32 i=a;if(i>=2)i=0;sprite_trail_reset_at_limit(ui_sprite_pair_trails[i],160,8);}
void sprite_trail_clear(s16*p,u8 n){s32 i;for(i=0;i<(s32)n;i++){*p++=0;}}
typedef struct {u8 pad[8];u8 count,value;s8 kind;u8 flag;} Rec;
void ui_slide_items_init(Rec*p,u8 n,s8 k){s32 i;for(i=0;i<(s32)n;i++,p++){p->count=n;p->value=0x80;p->kind=k;p->flag=0;}}
extern f32 choice_wave_amplitude;
u16 choice_wave_get_inverse_alpha(u8*p,u8 i){u16 r;if(i<p[1]){r=255-(*(s16*)(p+i*12+8)*255)/(u16)(choice_wave_amplitude*2.0f);if(r>=256)r=0;return r;}return 0;}