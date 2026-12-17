#define F(e,t,o) (*(t)((s8*)(e)+(o)))
extern s32 D_0893C00C,D_0896AC30;
s32 slot_decode_step(void){
u32 temp_4;u8 next;
if(F(&D_0896AC30,u32**,0x384)!=NULL){
u32*data=F(&D_0896AC30,u32**,0x384);u32*offsets=data+1;
u32 index=F(&D_0896AC30,u8*,0x390);u32 offset=offsets[index];
s32 value=F(&D_0896AC30,s32*,0x380);u8*payload=(u8*)data+offset;
F(&D_0893C00C,s32(**)(void*,s32),0x1c)(payload,value);
F(&D_0896AC30,s32*,0x388)=F(&D_0896AC30,s32*,0x388)+F(&D_0896AC30,s32*,0x3c4);
temp_4=F(&D_0896AC30,u8*,0x390)+1;switch((u32)(F(&D_0896AC30,u8*,0x390)=temp_4)<*F(&D_0896AC30,u32**,0x384)){case 0:return 1;default:return 0;}}return 1;}
