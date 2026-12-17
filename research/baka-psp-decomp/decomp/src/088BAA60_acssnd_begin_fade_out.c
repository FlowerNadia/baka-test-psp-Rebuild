typedef struct Obj Obj;
typedef struct VT {void *pad[8];void(*start)(Obj*);void(*stop)(Obj*,s32);void *x;s32(*status)(Obj*);} VT;
struct Obj {VT *vt;};
typedef struct {void *pad0[2];Obj *primary;u8 padC[0x5C];s32 flag,mode;u8 pad70[0x40];s32 b0;u8 padB4[12];s32 c0;} Owner;
typedef struct {Obj *obj;u8 state,type;u8 pad[2];void *channel;} Entry;
extern void acssnd_set_fading_flag(Owner*,s32);
extern void acssnd_forward_fade_event(void);
extern void acsfdr_start_fade(void*,s32,s32,s32,s32);
extern void acsfdr_set_start_callback(void*,void(*)(void),Owner*,s32);
extern void acsfdr_set_end_callback(void*,void(*)(void),Owner*,s32);
extern void acsfdr_finish_fade(void*);
void acssnd_begin_fade_out(Owner*p,Entry*e,s32 value,s32 type){
void *channel=e->channel;s32 immediate;
acssnd_set_fading_flag(p,1);
if(e->obj==p->primary && p->mode==1)immediate=1;
else {
s32 status=e->obj->vt->status(e->obj);
switch(status){case 2: if(!p->flag){immediate=0;break;} default:immediate=1;break;}
}
if(immediate==1){
acsfdr_start_fade(channel,-960,0,0,0);
acsfdr_set_start_callback(channel,acssnd_forward_fade_event,p,0);
acsfdr_set_end_callback(channel,acssnd_forward_fade_event,p,3);
acsfdr_finish_fade(channel);
e->obj->vt->start(e->obj);
}else{
acsfdr_start_fade(channel,-960,p->b0,value,p->c0);
acsfdr_set_start_callback(channel,acssnd_forward_fade_event,p,0);
acsfdr_set_end_callback(channel,acssnd_forward_fade_event,p,3);
}
if(e->obj==p->primary){
if(!p->flag && p->mode==1)e->obj->vt->stop(e->obj,0);
p->mode=0;
}
e->state=1;e->type=type;
}
