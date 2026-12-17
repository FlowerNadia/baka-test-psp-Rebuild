typedef struct {u32 pad; s32 step; u8 p8[4]; u8 c,d,e; u8 padf[0x2BC-15]; u8 state,pad2,enabled; s8 timer; u8 padc[2]; u16 alpha;} Fade;
extern Fade dialogue_script_state;
extern u8 system_save_live[];
extern void dialogue_reset_boxed_label(s32);
extern s32 msg_poll_advance(void);
void script_wait_center_caption(void) {
Fade *p=&dialogue_script_state;
s32 t;
if (!p->enabled) {dialogue_reset_boxed_label(0);p->step+=2;}
else if(p->state==1) {
if(!p->e) {t=p->alpha+16;p->alpha=t;if((u16)t<255)goto end;}
p->alpha=255;p->state=2;
} else if(p->state==2) {
if(system_save_live[0x15FF]) {
if(!p->e) {t=p->timer-1;p->timer=t;if((s8)t>=0)goto end;}
p->timer=0;p->state=3;
} else if(msg_poll_advance()){p->timer=0;p->state=3;}
} else {
if(!p->e){t=p->alpha-16;p->alpha=t;if((u16)t<255)goto end;}
p->step+=2;dialogue_reset_boxed_label(0);
}
end:p->c=0;p->e=0;
}