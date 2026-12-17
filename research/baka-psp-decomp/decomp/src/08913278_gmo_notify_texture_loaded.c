typedef struct { char pad0[0x14]; u32 flags; char pad18[0x10]; s32 *items; char pad2c[0x10]; s32 count; s32 current; f32 value; char pad48[0x14]; s32 sel; } Obj3;
extern s32 D_08956E80;
void gmo_set_model_color_multiplier(Obj3*p,s32 i){if(p){p->sel=i;if(i!=D_08956E80){p->flags|=8;return;}p->flags=(p->flags>>4<<4)|(p->flags&7);}}
extern void (*D_08AEA594)(void);
extern void (*D_08AEA58C)(void*);
extern char D_08949B6C[];
extern s32 (*D_08AEA590)(void);
void gmo_call_aux_notify(void){if(D_08AEA594)D_08AEA594();}
void gmo_notify_texture_loaded(void *p){if(D_08AEA58C){if(!p)p=D_08949B6C;D_08AEA58C(p);}}
s32 gmo_call_aux_query(void){s32 r=0;if(D_08AEA590)r=D_08AEA590();return r;}