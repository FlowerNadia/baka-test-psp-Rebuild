typedef struct Device{u8 pad[0x48];s32(*exists)(const char*,s32,s32);}Device;
extern void cvfs_split_device_path(char*,char*,const char*),cvfs_copy_default_device(char*),cvfs_prepend_device_if_needed(char*,char*);
extern Device*cvfs_find_device(char*);
extern void(*D_08ADAD2C)(void*,char*,s32);extern void*D_08ADAD30;extern char D_0894AC7C[];
static inline void logerr(char*msg,s32 n){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,msg,n);}
s32 cvfs_file_exists_ex(const char*a,s32 b,s32 c){char device[0x130],path[0x130];Device*d;s32 r=0;cvfs_split_device_path(device,path,a);if(!device[0]){cvfs_copy_default_device(device);if(!device[0]){logerr(D_0894AC7C,0);return 0;}}cvfs_prepend_device_if_needed(device,path);d=cvfs_find_device(device);if(d&&d->exists)r=d->exists(a,b,c);return r;}