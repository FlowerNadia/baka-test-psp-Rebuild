typedef struct BlendItem {u8 pad[0x40];f32 weight;} BlendItem;
typedef struct Blend {u8 pad[0x28];BlendItem**items;u8 pad2[0x10];s32 count,selected;f32 time;} Blend;
extern const f32 D_089568D4,D_089568D8;
void gmo_motion_set_weight(BlendItem*,f32);
void gmo_step_motion_crossfade(Blend*p,f32 delta){
f32 time=p->time,amount=delta,next,ratio;
s32 i,j;
if(time<0.0f)return;
if(delta<0.0f)amount=-delta;
next=time-amount;
if(next>0.0f){
ratio=next/time;
for(i=0;i<p->count;i++){
BlendItem*item=p->items[i];
if(item){
f32 weight=item->weight;
if(i==p->selected)weight=weight+((D_089568D4-weight)*amount)/time;
else weight=weight*ratio;
gmo_motion_set_weight(item,weight);
}}
p->time=next;
}else{
for(j=0;j<p->count;j++){
BlendItem*item=p->items[j];
if(item)gmo_motion_set_weight(item,j==p->selected?D_089568D4:0.0f);
}
p->time=D_089568D8;
}}