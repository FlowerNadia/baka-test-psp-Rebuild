extern u8 system_save_live[],game_runtime_flags[];
s32 options_have_changed(void){s32 n,i;n=0;i=0;do{if(system_save_live[0x1600+i]!=game_runtime_flags[0x24+i])n++;i++;}while(i<13);
if(((volatile u8*)system_save_live)[0x15f4]!=((volatile u8*)game_runtime_flags)[0x18])goto changed;
if(((volatile u8*)system_save_live)[0x15f5]!=((volatile u8*)game_runtime_flags)[0x19])goto changed;
if(((volatile u8*)system_save_live)[0x15f6]!=((volatile u8*)game_runtime_flags)[0x1a])goto changed;
if(((volatile u8*)system_save_live)[0x15f7]!=((volatile u8*)game_runtime_flags)[0x1b])goto changed;
if(((volatile u8*)system_save_live)[0x15f8]!=((volatile u8*)game_runtime_flags)[0x1c])goto changed;
if(((volatile u8*)system_save_live)[0x15f9]!=((volatile u8*)game_runtime_flags)[0x1d])goto changed;
if(((volatile u8*)system_save_live)[0x15fa]!=((volatile u8*)game_runtime_flags)[0x1e])goto changed;
if(((volatile u8*)system_save_live)[0x15fb]!=((volatile u8*)game_runtime_flags)[0x1f])goto changed;
if(((volatile u8*)system_save_live)[0x15fc]!=((volatile u8*)game_runtime_flags)[0x20])goto changed;
if(!n)goto same;changed:return 1;same:return 0;}