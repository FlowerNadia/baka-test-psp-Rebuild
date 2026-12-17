typedef struct AnimSource {u8 pad[0x20];void* table;u8 pad24[12];s32 count;u8 pad34[12];s32 field40;} AnimSource;
typedef struct AnimState {u8 pad[0x10];AnimSource*src;u8 pad14[44];s32 field40;u8 pad44[12];u32 flags;float t54,t58,t5C,t60,t64;} AnimState;
extern volatile f32 D_08956964;
extern f32 D_08956968;
extern u8 D_08956BF4[];
extern void gmo_bone_apply_channel(AnimState*,s32,s32,void*,s32,f32);
static __inline__ __attribute__((always_inline)) f32 inv_weight(f32 t){return D_08956964-t;}
void gmo_bone_finish_channel_blend(AnimState*p){
u32 clear=0xffff0000,flags=p->flags,low=flags&65535,active=low&~(flags>>16);
if(active){AnimSource*s=p->src;
if(active&64){f32 t=inv_weight(*(volatile f32*)&p->t54);gmo_bone_apply_channel(p,71,0,(u8*)s+176,16,t);if(D_08956968<t)clear|=64;}
if(active&1){f32 t=inv_weight(*(volatile f32*)&p->t58);gmo_bone_apply_channel(p,72,0,(u8*)s+128,3,t);if(D_08956968<t)clear|=1;}
if(active&2){f32 t=inv_weight(*(volatile f32*)&p->t5C);gmo_bone_apply_channel(p,75,0,(u8*)s+144,4,t);if(D_08956968<t)clear|=2;}
if(active&4){f32 t=inv_weight(*(volatile f32*)&p->t60);gmo_bone_apply_channel(p,76,0,(u8*)s+160,3,t);if(D_08956968<t)clear|=4;}
if(active&8){f32 t=inv_weight(*(volatile f32*)&p->t60);gmo_bone_apply_channel(p,77,0,(u8*)s+160,3,t);if(D_08956968<t)clear|=8;}
if(active&16){f32 t=inv_weight(*(volatile f32*)&p->t60);gmo_bone_apply_channel(p,225,0,(u8*)s+160,3,t);if(D_08956968<t)clear|=16;}
if(active&256){f32 t=inv_weight(*(volatile f32*)&p->t64);void*table=s->table;s32 count=*(volatile s32*)&s->count;if(!count){table=D_08956BF4;count=8;}gmo_bone_apply_channel(p,0x43,0,table,count,t);if(D_08956968<t)clear|=256;}
if(active&512){f32 t=inv_weight(*(volatile f32*)&p->t64);gmo_bone_apply_channel(p,0x4f,0,(u8*)s+0x44,1,t);if(D_08956968<t)clear|=512;}
flags=p->flags;if(active&2048){p->field40=s->field40;clear|=2048;}
}
p->flags=flags&~clear;
if(low){p->t54=0.0f;p->t58=0.0f;p->t5C=0.0f;p->t60=0.0f;p->t64=0.0f;}
}