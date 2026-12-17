typedef struct {u8 p[9];u8 bank;u8 q[46];struct {f32 value;u32 other;} values[2];u8 tail[56];} Slot;
extern Slot D_0896AC30[];
static inline s32 change(f32 *v,u16 amount,s8 direction) {
if(direction==1){{f32 value=*v + ((f32)amount * 0.00390625f);*v=value;}if(!(*v<1.f)){*v=1.f;return 1;}}
else if(direction==-1){{f32 delta=(f32)amount * 0.00390625f;*v = *v-delta;}if(*v<=0.f){*v=0.f;return 1;}}
else {*v=0.f;return 1;}return 0;
}
s32 slot_step_bank_alpha(u8 slot,u16 amount,s8 direction) {
s32 i,r,bank;
if(slot>=7){
bank=D_0896AC30[1].bank;
r=change(&D_0896AC30[1].values[bank].value,amount,direction);
for(i=2;i<7;i++) D_0896AC30[i].values[D_0896AC30[i].bank].value = D_0896AC30[1].values[bank].value;
return r;
}
return change(&D_0896AC30[slot].values[D_0896AC30[slot].bank].value,amount,direction);
}