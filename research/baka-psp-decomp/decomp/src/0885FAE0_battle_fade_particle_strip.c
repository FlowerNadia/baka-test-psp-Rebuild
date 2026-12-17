typedef struct {u8 p[8];s16 alpha;u8 q[2];u8 a,b;u8 r[0x28-0xe];s16 factor;u8 gap[2];u8 flag;u8 pad[3];s16 x,y;} Effects;
extern Effects D_08B0FEF8;
extern s32 (*D_0893C00C[])(void*,s32,s32);
extern void battle_step_strip_particles(void),sprite_set_active_resource(s32),texture_bind_direct(s32,s32,s32),sprite_draw_id_at(s32,s32,s32,s32,s32);
extern s32 sprite_resource_table[];
void battle_fade_particle_strip(u8 a){void*p=(u8*)&D_08B0FEF8+0x1a;if(a){D_0893C00C[18](p,16,255);return;}D_0893C00C[19](p,16,0);}
void battle_init_strip_particles(void){Effects*p=&D_08B0FEF8;s32 i;D_08B0FEF8.a=0;D_08B0FEF8.b=0;for(i=0;i<60;i++){p->flag=0;p->x=-24;p->y=42;p=(Effects*)((u8*)p+8);}for(i=0;i<600;i++)battle_step_strip_particles();}
s32 battle_step_intro_reveal(void){u8 a=D_0893C00C[18]((u8*)&D_08B0FEF8+0x28e,4,40);return (u8)(a+D_0893C00C[18]((u8*)&D_08B0FEF8+0x1e,16,255))==2;}
void battle_draw_strip_overlay(void){s32 a=((D_08B0FEF8.factor*D_08B0FEF8.alpha)/255)<<24; s32 c=a|0xffffff;sprite_set_active_resource(66);texture_bind_direct(sprite_resource_table[0x420/4]+12,0,0);sprite_draw_id_at(375,176,42,65535,c);}