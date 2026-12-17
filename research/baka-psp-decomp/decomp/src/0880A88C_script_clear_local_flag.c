typedef struct{u8 bytes[3584];} Flags;extern Flags scenario_session;
s32 script_test_local_flag(s32 a){s32 x=a&65535; s32 r=0;if(x<=0){u8*p=scenario_session.bytes+(x>>3);r=((s32)p[0x3c]>>(x&7))&1;}return r;}
void script_set_local_flag(s32 a){s32 x=a&65535;if(x<=0){u8*p=scenario_session.bytes+(x>>3);p[0x3c]|=1<<(x&7);}}
void script_clear_local_flag(s32 a){s32 x=a&65535;if(x<=0){u8*p=scenario_session.bytes+(x>>3);p[0x3c]&=~(1<<(x&7));}}
s32 script_local_flag_list_step(void*a){u16*p=(u16*)((u8*)a+4);u16 v=*p;s32 sum=0,count=0,r;if(v!=65535){do{sum=(sum+script_test_local_flag(v))&255;p++;v=*p;count=(count+1)&255;}while(v!=65535);}r=sum==count?1:(count+3)&255;return r&255;}