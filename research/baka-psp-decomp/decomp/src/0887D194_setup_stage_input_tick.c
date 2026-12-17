typedef struct {u8 pad[0x90];u8 state,index,a92,a93,a94,count,pages,selected,a98,timer,a9a,a9b,a9c,next,a9e;s8 direction;s16 offsets[5],x,alpha,beta;f32 scale1,scale2;} Menu;
typedef struct {u8 pad[0xa0];s16 offsets[1];} OffsetView;
extern Menu setup_scene_state;
extern s16 D_08AD8E40[];
extern s32 (*pad_api[])(s32);
extern void voice_play_group_for_character(s32,s32);
extern void sound_play_rotating_effect(s32);
extern void setup_render_stage_info(void);
extern void setup_reset_stage_scroll(void);
extern void setup_begin_stage_scroll(s32);
extern void choice_anim_set_amplitude(s32);
extern s32 wave_items_step(void*,void*);
#define B(o) (((u8*)&setup_scene_state)[o])
static inline s32 animx194(s32 n,s32 d){return n*55/d;}
s32 setup_stage_input_tick(void) {
s32 input=pad_api[4](0); s32 i; s32 selection; s32 n,c,denom; s8 dir,d0;u8 v,old,nx; OffsetView *p;s16 *q;f32 f;
pad_api[3](0);
switch((u32)setup_scene_state.state){
case 0:
setup_scene_state.count=8;
{s32 rounded=setup_scene_state.count+7;rounded=(rounded/8)*8;setup_scene_state.pages=rounded/8;}
setup_scene_state.state=1;voice_play_group_for_character(0x4a,B(0x44));done:return 0;
case 1:choice_anim_set_amplitude(240);if(wave_items_step((u8*)&setup_scene_state+0x600,(u8*)&setup_scene_state+0xc6))setup_scene_state.state=2;goto done;
case 2:
if(input&0x2000){selection=(setup_scene_state.index>=8)?B(0xb0+setup_scene_state.index):setup_scene_state.index;setup_scene_state.selected=selection;B(8)=setup_scene_state.index;setup_scene_state.state=5;sound_play_rotating_effect(0);}
else if(input&0x4000){B(1)=4;B(3)=1;B(8)=setup_scene_state.index;setup_scene_state.state=0;sound_play_rotating_effect(1);}
else if(input&0x80){v=7;if(setup_scene_state.index)v=setup_scene_state.index-1;setup_scene_state.next=v;setup_scene_state.state=3;sound_play_rotating_effect(2);setup_reset_stage_scroll();setup_begin_stage_scroll(1);}
else if(input&0x20){v=0;if(setup_scene_state.index!=7)v=setup_scene_state.index+1;setup_scene_state.next=v;setup_scene_state.state=3;sound_play_rotating_effect(2);setup_reset_stage_scroll();setup_begin_stage_scroll(-1);}goto done;
case 3:
setup_scene_state.timer++;v=setup_scene_state.timer;
i=0;q=D_08AD8E40;denom=10;f=v*0.13f;d0=setup_scene_state.direction;p=(OffsetView*)&setup_scene_state;dir=d0;
do{n=(*q*v)/denom;i++;q++;c=i<5;p->offsets[0]=n;p->offsets[0]=p->offsets[0]*dir;p=(OffsetView*)((u8*)p+2);}while(c);
setup_scene_state.x=animx194(v,denom);
f=f/10.0f;
setup_scene_state.scale1=f+0.74f;setup_scene_state.scale2=1.0f-f;
setup_scene_state.alpha=(denom-v)*255/denom;
setup_scene_state.x=setup_scene_state.x*dir;
if(v>=10){setup_scene_state.a92=0;setup_scene_state.a93=1;setup_scene_state.alpha=0;setup_scene_state.timer=0;old=setup_scene_state.index;nx=setup_scene_state.next;setup_scene_state.index=nx;setup_render_stage_info();setup_scene_state.index=old;setup_scene_state.state=4;}goto done;
case 4:
setup_scene_state.timer++;v=setup_scene_state.timer;i=0;denom=10;q=D_08AD8E40;d0=setup_scene_state.direction;p=(OffsetView*)&setup_scene_state;dir=d0;f=v*0.13f;
do{p->offsets[0]=*q+(*q*v)/denom;p->offsets[0]=p->offsets[0]*dir;p=(OffsetView*)((u8*)p+2);q++;i++;}while(i<5);
setup_scene_state.x=animx194(v,denom)+55;f=f/10.0f;
setup_scene_state.scale1=f+0.87f;setup_scene_state.scale2=0.87f-f;setup_scene_state.beta=v*255/denom;
setup_scene_state.x=setup_scene_state.x*dir;
if(v>=10){setup_scene_state.beta=0;setup_scene_state.index=setup_scene_state.next;setup_reset_stage_scroll();setup_scene_state.state=2;}goto done;
default:setup_scene_state.state=0;return 1;
}return 0;}