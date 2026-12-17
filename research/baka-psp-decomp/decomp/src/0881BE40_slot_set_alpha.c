typedef struct{u8 pad[0x38];f32 value;} Cell39;typedef struct{u8 bytes[976];} Table39;extern Table39 D_0896AC30;
void slot_set_alpha(u8 a,u8 b,f32 f){s32 index=a,mode=b;if(!(f<=1.0f))f=1.0f;else if(f<0.0f)f=0.0f;
if(index>=7){s32 i=1,offset=128;u8*p=D_0896AC30.bytes+128;do{u8 bank=mode?p[9]:(p[9]^1);i++;((Cell39*)((offset+bank*8)+D_0896AC30.bytes))->value=f;offset+=128;p+=128;}while(i<7);}
else{s32 offset=index<<7;u8*p=D_0896AC30.bytes+offset;u8 bank=mode?p[9]:(p[9]^1);((Cell39*)((offset+bank*8)+D_0896AC30.bytes))->value=f;}}