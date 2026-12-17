extern u8 scene_manager[], asset_io_manager[];
extern s32 asset_power_callback_id;
extern u32 asset_checksum_seed,D_0893B714;
s32 asset_get_ioctl_input(s32);
s32 sceIoIoctl(s32,u32,s32,s32,s32,s32);
s32 scePowerUnregisterCallback(s32);
s32 scene_set_return_id(s32 a){scene_manager[0x1b]=a;return 0;}
s32 asset_apply_file_ioctl(s32 a,s32 b){s32 r=0;if(sceIoIoctl(a,0x04100001,asset_get_ioctl_input(b),16,0,0)!=0)r=-1;return r;}
void asset_unregister_power_callback(void){if(asset_power_callback_id!=-1){scePowerUnregisterCallback(*(s32*)(asset_io_manager+0x64));asset_power_callback_id=-1;}}
s32 asset_verify_dual_checksum(u64 *p,s32 n){
u64 a=((u64)D_0893B714<<32)|asset_checksum_seed,b=a;
u64 e=p[(n-16)/8], f=p[(n-8)/8];
n-=16;while(n>0){a+=*p++;b+=*p++;n-=16;}
return e==a && f==b;
}