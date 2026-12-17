typedef struct {u32 pad[2];u32 time;u8 tail[68];} Record;
extern Record save_slot_cache[];extern u8 D_00034BC0[];
void ui_draw_two_digits_at(s32,s32,s16,s16,s32,s32);void sprite_draw_id_at(s32,s16,s16,s32,s32);
static inline s32 minute(Record*p,s32 over){if(over)return 59;return (p->time/3600U%60U)&65535;}
void save_menu_draw_playtime(u8 id,s16 x,s16 y,s32 color){
Record*p=&save_slot_cache[id];s32 over=0;s16 yy=y+14;
s32 hours=(p->time/(u32)D_00034BC0)&65535;
s32 mins;s16 xx;if(hours>=100){over=1;hours=99;}
ui_draw_two_digits_at(14,hours,(s16)(x+220),yy,color,3);
mins=minute(p,over);
xx=x+238;ui_draw_two_digits_at(14,mins,xx,yy,color,3);
sprite_draw_id_at(7,(s16)(x+232),yy,65535,color);}