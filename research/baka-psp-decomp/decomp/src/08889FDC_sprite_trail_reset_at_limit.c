typedef struct {char pad[0x28];void (*fn)(s16,s16*,s32);} Ops;
extern Ops D_0893C00C;
extern s16 ui_sprite_pair_trails[2][8];
extern void sprite_trail_clear(s16*,u8);
void sprite_trail_step(s16*,s16,u8);
void ui_sprite_pair_step_trail(u8 a){s32 i=a;if(i>=2)i=0;sprite_trail_step(ui_sprite_pair_trails[i],160,8);}
void ui_sprite_pair_clear_trail(u8 a){s32 i=a;if(i>=2)i=0;sprite_trail_clear(ui_sprite_pair_trails[i],8);}
s32 sprite_trail_reset_at_limit(s16*p,s16 v,u8 n){if((v>0&&p[n-1]>=v)||(v<0&&v>=p[n-1])){sprite_trail_clear(p,n);return 1;}return 0;}
void sprite_trail_step(s16*p,s16 v,u8 n){s32 i;D_0893C00C.fn(v,p,1);i=n-2;if(i>=0){p+=i;do{p[1]=p[0];--i;--p;}while(i>=0);}}