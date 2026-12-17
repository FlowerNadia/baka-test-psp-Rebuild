extern int gzip_parse_header(int,int,int*,int*,int,int);
int gzip_get_comment(int a){int v;a=gzip_parse_header(a,0,0,&v,0,0);if(a<0)v=0;return v;}
typedef struct{u8 pad[0x842];s16 previous;u16 x,y;s8 a,b,c,d;u8 pad2[0x19];u8 enabled;u8 gap[0xc];s8 page;u8 rest[5];} Menu;
extern Menu savedata_work;
extern void save_menu_draw_grid(void),save_menu_draw_prompt(s32),sound_play_rotating_effect(s32),save_menu_page_refresh_noop(s32),save_menu_reset_motion(void*,void*,s32);
void save_menu_draw_if_active(u8 a){if(savedata_work.enabled){save_menu_draw_grid();save_menu_draw_prompt(a);}}
s32 save_menu_next_page(void){s32 v=savedata_work.page+10,next;if(v>=100)next=(s8)(savedata_work.page-90);else next=(s8)v;savedata_work.page=next;savedata_work.a=1;savedata_work.c=0;savedata_work.d=1;savedata_work.b=0;save_menu_reset_motion(&savedata_work.x,&savedata_work.y,1);save_menu_page_refresh_noop(255);sound_play_rotating_effect(2);return 0;}
typedef struct{u8 pad[28];u16 year,month,day;u8 rest[46];} DateRec;
extern DateRec save_slot_cache[];
s32 save_slot_weekday_index(u8 a){if(a<100){DateRec*p=&save_slot_cache[a];s32 m=p->month;s32 y=p->year;return (y+y/4-y/100+y/400+(m*13+8)/5+p->day)%7&255;}return 0;}