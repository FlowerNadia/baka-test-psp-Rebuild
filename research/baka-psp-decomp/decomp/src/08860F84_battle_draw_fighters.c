typedef struct{u8 pad[0x18];f32 fade;u8 p1c[8];s16 x,y;} Panel;
typedef struct{u8 p0[5];u8 mode;u8 p6[2];s16 alpha;u8 pa[8];s16 x1,x2;u8 p16[0x283];u8 marker,timer;} DrawState;
typedef struct{u8 pad[0x430];u8 *a;u8 gap1[12];u8*b;u8 gap2[44];u8*c;} DrawRegistry;
extern DrawState D_08B0FEF8;extern DrawRegistry sprite_resource_table;
extern struct{u32 p[3];f32(*fn)(u8);} D_0893C00C;
extern u8 D_00FFFFFF;
extern Panel*battle_get_fighter(s32);
extern s32 battle_get_result(void);
extern void sprite_set_active_resource(u16),texture_bind_direct(void*,s32,s32),texture_bind_with_offsets(void*,s32,s32),battle_draw_fighter_quad(Panel*,s32,s32),sprite_draw_id_at(u16,s16,s16,u16,u32);
#define DRAW(who,id,ptr,a,b) do {p=battle_get_fighter(who);sprite_set_active_resource(id);texture_bind_direct(r->ptr+12,1,1);if(p->fade==0.0f){sprite_set_active_resource(id);texture_bind_direct(sprite_resource_table.ptr+12,0,0);}battle_draw_fighter_quad(p,a,b);}while(0)
void battle_draw_fighters(void){
Panel*p;u32 color;DrawState *st=&D_08B0FEF8;DrawRegistry *r=&sprite_resource_table;s32 one=1;
if(!st->mode){DRAW(1,0x44,b,1,0);DRAW(0,0x43,a,0,1);}else{DRAW(0,0x43,a,0,1);DRAW(1,0x44,b,1,0);}
if(st->marker){
u16 amount=(s32)(D_0893C00C.fn(st->timer)*255.0f);
color=((st->alpha*amount/255)<<24)|(u32)&D_00FFFFFF;
sprite_set_active_resource(0x47);texture_bind_with_offsets(r->c+12,0,0);
if(battle_get_result()==one){p=battle_get_fighter(0);sprite_draw_id_at(0x18a,(s16)(p->x+st->x2+st->x1+2),(s16)(p->y+102),65535,color);goto end;}
if(battle_get_result()==2){p=battle_get_fighter(1);sprite_draw_id_at(0x18a,(s16)(p->x+st->x2+st->x1+44),(s16)(p->y+102),65535,color);}
}
end:;
}
