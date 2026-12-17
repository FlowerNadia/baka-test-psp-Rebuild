typedef struct{u8 pad[24];union{u32 flags;struct{u32 low:31;u32 high:1;}bits;};void*items[8];s32 count;u8 pad40[12];u32 field[5];f32 aux,v64,v68;u32 dirty;f32 weights[5];}Blend;
extern const f32 D_08956D00,D_08956D04;extern void gmo_layer_set_uv_transform(void*,f32*);extern void*gmo_vec4_set(void*,f32,f32,f32,f32);extern f32*gmo_unpack_rgba8(f32*,const u32*);extern u32*gmo_pack_rgba8(u32*,const f32*);extern f32*gmo_lerp_float_array(f32*,const f32*,const f32*,s32,f32);
void gmo_material_apply_channel(Blend*obj,s32 mode,s32 channel,f32*input,f32 amount){f32 quat[4],tmp[4];void*field;s32 bit,index;f32 total;u32 dirty;u32 d2;
if(!obj)return;if(!input)return;switch(mode){
case 0x82:if(!(obj->flags&1))obj->flags|=0x10000;if((s32)obj->flags>=0){gmo_material_apply_channel(obj,0x85,channel,input,amount);{u32 clear=obj->flags;clear=__builtin_allegrex_ins(clear,0,31,1);obj->flags=clear;}}field=&obj->field[0];bit=1;index=0;goto blend;
case 0x83:field=&obj->field[1];bit=2;index=1;goto blend;
case 0x84:if(!(obj->flags&4))obj->flags|=0x40000;field=&obj->field[2];bit=4;index=2;goto blend;
case 0x85:obj->flags|=0x80000000;field=&obj->field[3];bit=8;index=3;goto blend;
case 0x86:if(!(obj->flags&16))obj->flags|=0x100000;gmo_vec4_set(quat,D_08956D00,D_08956D00,D_08956D00,*input);input=quat;field=&obj->field[4];bit=16;index=4;
blend:total=obj->weights[index]+amount;if(D_08956D00<total)total=D_08956D00;amount/=total;obj->weights[index]=total;gmo_unpack_rgba8(tmp,field);gmo_lerp_float_array(tmp,tmp,input,4,amount);gmo_pack_rgba8(field,tmp);
if(index==1){dirty=(u32)&obj->aux;gmo_lerp_float_array((f32*)dirty,(f32*)dirty,input+4,1,amount);}if(D_08956D04<total)bit|=bit<<16;d2=obj->dirty|bit;store:obj->dirty=d2;break;
case 0x87:d2=obj->dirty|0x200020;obj->v64=*input;goto store;
case 0x88:d2=obj->dirty|0x400040;obj->v68=*input;goto store;
case 0x98:if(channel>=0){if(channel<obj->count){mode=obj->dirty;bit=0x01000100;mode|=bit<<channel;obj->dirty=mode;dirty=(u32)obj->items[channel];gmo_layer_set_uv_transform((void*)dirty,input);}}break;}}
