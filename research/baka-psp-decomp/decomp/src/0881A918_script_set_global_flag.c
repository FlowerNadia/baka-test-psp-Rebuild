typedef struct{u8 bytes[5680];} Flags39;extern Flags39 system_save_live;
extern s32 bitset_test_bounded(void*,s32,s32);extern void bitset_set_bounded(void*,u16,s32);
s32 script_test_global_flag(s32 a){s32 x=(u16)a;return bitset_test_bounded(&system_save_live.bytes[0x13B0],x,1);}
void script_set_global_flag(s32 a){u16 x=a;bitset_set_bounded(&system_save_live.bytes[0x13B0],x,1);}
void script_clear_global_flag(s32 a){s32 x=a&65535;if(x<=0){u8*p=system_save_live.bytes+(x>>3);p[0x13B0]&=~(1<<(x&7));}}
s32 script_global_flag_list_step(void*a){u16*p=(u16*)((u8*)a+4);u16 v=*p;s32 sum=0,count=0;if((s16)v!=-1){do{sum=(sum+script_test_global_flag(v))&255;p++;v=*p;count=(count+1)&255;}while((s16)v!=-1);}return sum==count?1:(count+3)&255;}