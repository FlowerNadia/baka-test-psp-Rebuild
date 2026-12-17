extern char D_00FFFFFF[];
typedef struct MenuState {u8 pad0[690];s16 alpha;u8 pad2b4[484];u8 flash;u8 timer;u8 left;u8 right;u8 pad49c[1128];u8 page;s8 sub;u8 pad906[3];u8 enabled;volatile u8 selected;u8 item;u8 pad90c[3];u8 count;u8 pad910[38];u8 mode;u8 pad937[801];s16 x;s16 y;} MenuState;
typedef struct {u8 pad[96];u8 *font;} FontHolder;
typedef struct { s16 x, y; } Vec2;
typedef struct { Vec2 saved; Vec2 sel; } Locals;
extern MenuState dialogue_script_state;
extern FontHolder sprite_resource_table;
extern void sprite_set_active_resource(s32);
extern void sprite_anim_reset_counter(s32);
extern void texture_bind_with_offsets(void*,s32,s32);
extern void sprite_draw_id_at(s32,s32,s32,s32,u32);
extern void sprite_draw_x_advance_at(s32,s32,s32,s32,s32,u32);
extern s32 backlog_draw_entry(s32,s32,s16,s16,u32);
extern void ui_scrollbar_update_thumb(s32,s32,s32,s32);
extern void ui_scrollbar_draw(s32,s32,s32,s32,u32);
#define p (&dialogue_script_state)
void backlog_draw(void){
Locals l;
s32 selX,selY;
u8 item,selItem; s32 start,index,selIndex;u32 color; s32 result;
if(!p->enabled)return;if(!p->alpha)return;
item=p->item;l.saved.x=p->x;l.saved.y=p->y;p->x=38;p->y=-173;
start=0;
if(p->page==0){p->y+=92;}
else if(p->page==1){if(p->sub==0){start=1;p->y+=92;}}
else if(p->page==2){if(p->sub==0&&p->count==2){start=1;p->y+=92;}}
else if(p->sub<2&&p->count==2){start=1;p->y+=92;}
if(p->mode==1){sprite_set_active_resource(6);sprite_anim_reset_counter(3);}
color=(p->alpha<<24)|(u32)D_00FFFFFF;
sprite_set_active_resource(6);texture_bind_with_offsets(sprite_resource_table.font+12,0,0);
sprite_draw_id_at(38,44,-2,65535,color);
sprite_draw_x_advance_at(39,388,88,-2,65535,color);
sprite_draw_id_at(40,44,90,65535,color);
sprite_draw_x_advance_at(41,414,62,90,65535,color);
sprite_draw_id_at(42,44,182,65535,color);
sprite_draw_x_advance_at(43,390,86,182,65535,color);
color=(((p->alpha*255)/255)<<24)|(u32)D_00FFFFFF;
l.sel.x=p->x;l.sel.y=p->y;index=0;selIndex=0;selItem=item;
{s32 count=p->count; s32 go=index<count;selX=l.sel.x;selY=l.sel.y;
if(go){
do{
s32 selected=p->selected; s16 x=p->x,y=p->y;u8 current=start;
if(selected==2){item++;if(item>=4)item=0;}
else {item--;if(item>=4)item=3;}
if(selected==start){selX=x-16;selY=y;selIndex=current;selItem=item;}
else{backlog_draw_entry(current,item,x,y,color);}p->y+=92;
index++;start++;
}while(index<p->count);
color=(p->alpha<<24)|0xffffff;l.sel.y=selY;l.sel.x=selX;selX=l.sel.x;selY=l.sel.y;
}
}
color=(p->alpha<<24)|0xffffff;
p->x=selX;p->y=selY;
result=backlog_draw_entry(selIndex,selItem,p->x,p->y,color);
color=(p->alpha<<24)|0xffffff;p->x=l.saved.x;p->y=l.saved.y;
if(!result){sprite_set_active_resource(6);sprite_anim_reset_counter(3);}
{ s32 sub=(u16)(s8)p->sub;sprite_set_active_resource(6);texture_bind_with_offsets(sprite_resource_table.font+12,1,1);ui_scrollbar_update_thumb(0,(p->page+1)&65535,sub,0);}
ui_scrollbar_draw(0,462,2,65535,color);
if(p->flash){s32 t=p->timer+1;p->timer=t;if((u8)t>=30){p->timer=0;p->flash=0;p->left=0;p->right=0;}}
sprite_draw_id_at(((p->left!=0)+47)&65535,466,6,65535,color);
sprite_draw_id_at(((p->right!=0)+49)&65535,466,258,65535,color);
sprite_draw_id_at(44,0,0,65535,color);sprite_draw_id_at(45,0,90,65535,color);sprite_draw_id_at(46,0,182,65535,color);
}
#undef p
