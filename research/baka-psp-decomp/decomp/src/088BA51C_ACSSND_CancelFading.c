typedef struct {s32 x; s8 state,prev; s16 pad; s32 handle;} FadeRec;
typedef struct {s32 pad[4];s32 current; s32 x;FadeRec rec[5];s32 pad54; s32 init; s32 more[2];s32 pending;} FadeObj;
extern s32 acssnd_get_fading_flag(FadeObj*);
extern void acssnd_lock(void),acssnd_unlock(void),acssnd_forward_fade_event(void);
extern void acs_report_error(char*),acsfdr_reverse_fade(s32);
extern void acsfdr_set_start_callback(s32,void(*)(void),FadeObj*,s32),acsfdr_set_end_callback(s32,void(*)(void),FadeObj*,s32);
extern void acssnd_rewind_voice(FadeObj*),acssnd_advance_voice(FadeObj*);
extern char D_0894CD90[];
void ACSSND_CancelFading(FadeObj *a){
FadeRec *r;FadeObj *slot;s32 state,h;
if(!a->init){acs_report_error(D_0894CD90);return;}
if(acssnd_get_fading_flag(a)!=1)return;
acssnd_lock();slot=(FadeObj*)((char*)a+a->current*12);r=&slot->rec[0];state=slot->rec[0].state;h=slot->rec[0].handle;
switch(state){case 0:break;case 1:slot->rec[0].state=2;acsfdr_set_start_callback(h,acssnd_forward_fade_event,a,1);acsfdr_set_end_callback(h,acssnd_forward_fade_event,a,4);slot->rec[0].prev=0;break;
case 2:slot->rec[0].state=1;acsfdr_set_start_callback(h,acssnd_forward_fade_event,a,0);acsfdr_set_end_callback(h,acssnd_forward_fade_event,a,3);slot->rec[0].prev=state;break;}
acsfdr_reverse_fade(h);
if(a->pending && r->state==1){acssnd_rewind_voice(a);r=(FadeRec*)((char*)a+a->current*12);if(((FadeObj*)r)->rec[0].state)ACSSND_CancelFading(a);else acssnd_advance_voice(a);}
acssnd_unlock();
}
