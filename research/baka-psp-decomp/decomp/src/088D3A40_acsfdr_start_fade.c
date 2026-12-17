typedef struct {s8 state;u8 pad[3];s32 step,x,y,count,value;u8 pad18[4];s32 old,v20,target,previous;} Tween;
extern s32 acsfdr_volume_to_position(Tween*,s32);
extern void acsfdr_invoke_start_callback(Tween*);
void acsfdr_start_fade(Tween*__restrict__ a,s32 b,s32 c,s32 d,s32 e){
 s64 address=(s32)a; s32 *p; address+=4; p=(s32*)(u32)address; s32 step=0x316938; s32 old=a->old;
 a->previous=a->target;a->target=b;
 if(c>0){s32 v=acsfdr_volume_to_position(a,b);step=(v-acsfdr_volume_to_position(a,old))/c;}
 *p=step;a->value=e;a->count=d;a->x=0;a->y=0;
 if(d<=0){a->state=2;acsfdr_invoke_start_callback(a);}else a->state=1;
}