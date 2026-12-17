typedef struct {s16 x,y,a,b,c;u8 fA,fB,enable,id,index,style;u32 color,text;} Draw;
typedef struct {u8 pad27[0x27];u8 id;u8 pad28[4];u16 selected;u8 pad2e[0x102];volatile u8 old;u8 pad131[0x21];u8 a,b;} Menu;
typedef struct {u8 pad[0x154];Menu menu;u8 pad2a8[0x35c];u8 active;u8 pad605[7];s8 dir;u8 time;} State;
extern State extras_menu_state;
extern u8 D_0046375A[],D_00FFFFFF[];
extern struct {u8 pad[0x1C0];u8 *ptr;} sprite_resource_table;
extern void sprite_set_active_resource(s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern u8 extras_offset_index(s32,s8,s32);
extern void extras_draw_track_item(Draw*);
extern s16 extras_track_row_x(s16);
extern void memset(void*,s32,u32);
static inline u8 animate_id(s32 direction,s32 current){return extras_offset_index(current,(direction>0?-3:3)-direction,10);}
void extras_draw_track_list(u32 arg0) {
 Draw d;
 u32 hi;
 State *st=&extras_menu_state;
 s32 alpha;
 s16 offset,other;
 s16 y;
 u8 id,first;
 s32 i;
 Menu *m=&st->menu;
 if(st->active) {
 y=-32;if(st->dir>0)y=32;
 offset=y*(12-st->time)/12;
 other=y*st->time/12;
 y=offset+6;
 }else {other=0;y=6;offset=0;}
 first=extras_offset_index(m->id,-3,10);
 alpha=((arg0&0xFF000000)>>24)&255;
 hi=alpha<<24;
 id=first;
 for(i=0;i<7;i++) {
 s16 x;
 sprite_set_active_resource(28);
 texture_bind_with_offsets(sprite_resource_table.ptr+12,0,0);
 x=extras_track_row_x(y);
 memset(&d,0,24);
 d.enable=1;
 if(id==m->selected) {
 if(i==3)d.fA=1;else d.fB=1;
 d.a=94;d.c=101;d.style=1;d.b=96;d.text=arg0;
 }else if(i==3)d.enable=0;
 else {d.a=95;d.c=104;d.style=0;d.b=97;d.text=hi|0x46375A;}
 d.index=i;d.id=id;d.color=arg0;d.x=x;d.y=y;
 extras_draw_track_item(&d);
 y+=32;
 id=extras_offset_index(id,1,10);
 }
 memset(&d,0,24);d.enable=1;
 if(st->active) {
 u32 a,b,rgb,ah,bh;
 State *s2;
 a=alpha*(12-st->time)/12;
 rgb=arg0&(u32)D_00FFFFFF;
 b=alpha*st->time/12;
 ah=(a&255)<<24;
 a=ah|rgb;
 bh=(b&255)<<24;
 b=bh|rgb;
 extras_track_row_x(y);
 if(st->dir>0)d.y=offset+70;else d.y=offset+134;
 {s16 x=extras_track_row_x(d.y);s2=st;d.x=x;}
 {u8 old=m->old;s8 direction=s2->dir;d.id=old;d.index=3-direction;}
 if(d.id==m->selected) {d.fB=1;d.fA=0;d.text=arg0;d.a=94;d.c=101;d.style=1;d.b=96;} else {d.fB=0;d.fA=1;d.text=a;d.a=93;d.c=98;d.style=1;d.b=96;}
 d.color=a;extras_draw_track_item(&d);
 if(d.id==m->selected) {d.fB=1;d.text=arg0;d.a=94;d.c=101;d.style=1;d.b=96;}
 else {d.text=bh|(u32)D_0046375A;d.a=95;d.c=104;d.style=0;d.b=97;}
 d.fA=0;d.color=b;extras_draw_track_item(&d);
 d.y=(st->dir>0?6:198)-other;{s16 x=extras_track_row_x(d.y);State *s3=st;d.x=x;
 {u8 current=m->id;s8 direction=s3->dir;u8 r;
 r=animate_id(direction,current);{u8 index=7;d.id=r;d.index=index;}}}
 if(d.id==m->selected) {d.fB=1;d.text=arg0;d.a=94;d.c=101;d.style=1;d.b=96;} else {d.fB=0;d.text=hi|0x46375A;d.a=95;d.c=104;d.style=0;d.b=97;}
 d.fA=0;d.color=arg0;extras_draw_track_item(&d);
 d.y=offset+102;d.x=extras_track_row_x(d.y);
 {u8 cur=m->id;d.id=cur;d.index=3;}
 if(d.id==m->selected) {d.fB=1;d.text=arg0;d.a=94;d.c=101;d.style=1;d.b=96;}
 else {d.fB=0;d.text=ah|0x46375A;d.a=95;d.c=104;d.style=0;d.b=97;}
 d.fA=0;d.color=a;extras_draw_track_item(&d);
 if(d.id==m->selected) {d.text=arg0;d.a=94;d.c=101;d.style=1;d.b=96;} else {d.fA=1;d.text=b;d.a=93;d.c=98;d.style=1;d.b=96;}
 d.color=b;extras_draw_track_item(&d);
 } else {
 m->a=0;m->b=0;d.y=102;d.x=extras_track_row_x(d.y);
 {u8 cur=m->id;d.index=3;d.id=cur;}d.color=arg0;d.text=arg0;
 if(d.id==m->selected) {d.fB=1;d.fA=0;d.a=94;d.c=101;d.style=1;d.b=96;} else {d.fB=0;d.fA=1;d.a=93;d.c=98;d.style=1;d.b=96;}
 extras_draw_track_item(&d);
 }
}