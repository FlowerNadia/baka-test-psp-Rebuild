typedef struct AnimSource {u8 pad[0x4c]; f32 values[8];} AnimSource;
typedef struct ChildData {u32 x,y,flags;u8 pad[0x34];f32 value[4];} ChildData;
typedef struct Child {ChildData *data;} Child;
typedef struct Anim {u8 pad[0x10];AnimSource *source;s32 unk14,index;Child *children[8];s32 count;u8 gap[0x24];f32 x,y;u32 flags;volatile f32 weights[5];} Anim;
extern volatile f32 D_08956D2C;
extern f32 D_08956D30;
extern void gmo_unpack_rgba8(f32*,f32*);
extern void gmo_material_apply_channel(Anim*,s32,s32,f32*,s32,f32);
extern void gmo_layer_set_uv_transform(Child*,f32*);
void gmo_material_finish_blend(Anim*a){
f32 buf[5];u32 cleared=0xFFFF0000,flags=a->flags; s32 low=flags&65535; s32 pending=low&~(flags>>16);s32 i;AnimSource*s;
if(pending){s=a->source;
if(pending&1){f32 weight=a->weights[0];f32 t=D_08956D2C-weight;s32 mask;gmo_unpack_rgba8(buf,&s->values[0]);gmo_material_apply_channel(a,0x82,0,buf,4,t);mask=1;if(a->index>=0){pending=__builtin_allegrex_ins(pending,0,3,1);mask=9;}if(D_08956D30<t)cleared|=mask;}
if(pending&2){f32 weight=a->weights[1];f32 t=D_08956D2C-weight;gmo_unpack_rgba8(buf,&s->values[1]);buf[4]=s->values[5];gmo_material_apply_channel(a,0x83,0,buf,5,t);if(D_08956D30<t)cleared|=2;}
if(pending&4){f32 weight=a->weights[2];f32 t=D_08956D2C-weight;gmo_unpack_rgba8(buf,&s->values[2]);gmo_material_apply_channel(a,0x84,0,buf,4,t);if(D_08956D30<t)cleared|=4;}
if(pending&8){f32 weight=a->weights[3];f32 t=D_08956D2C-weight;gmo_unpack_rgba8(buf,&s->values[3]);gmo_material_apply_channel(a,0x85,0,buf,4,t);if(D_08956D30<t)cleared|=8;}
if(pending&16){f32 weight=a->weights[4];f32 t=D_08956D2C-weight;gmo_unpack_rgba8(buf,&s->values[4]);gmo_material_apply_channel(a,0x86,0,&buf[3],1,t);if(D_08956D30<t)cleared|=16;}
if(pending&32){cleared|=32;a->x=s->values[6];}
if(pending&64){cleared|=64;a->y=s->values[7];}
if(pending&0xFF00){i=0;if(a->count>0){s32 base=0x100;Child **p=a->children;do{s32 bit=base<<i;if(pending&bit){Child*c=*p;ChildData*d;cleared|=bit;d=c->data;gmo_layer_set_uv_transform(c,d->flags&1?d->value:NULL);}i++;p++;}while(i<a->count);}}
flags=a->flags;
}
a->flags=flags&~cleared;
if(low){a->weights[4]=0;a->weights[0]=0;a->weights[1]=0;a->weights[2]=0;a->weights[3]=0;}
}