typedef struct Dev {u8 pad[64];s32(*exists)(char*);} Dev;
extern void cvfs_split_device_path(char*,char*,const char*);
extern void cvfs_copy_default_device(char*);
extern void cvfs_prepend_device_if_needed(char*,char*);
extern Dev*cvfs_find_device(char*);
extern void crw_strcpy_ignoring_capacity(char*,s32,const char*);
extern void(*D_08ADAD2C)(s32,const char*,s32);
extern s32 D_08ADAD30;
extern char D_0894AC10[],D_0894AC38[],D_0894AC58[];
static inline Dev*lookup(char*dev,char*file,const char*name){Dev*p;
 cvfs_prepend_device_if_needed(dev,file);p=cvfs_find_device(dev);
 if(!p){cvfs_copy_default_device(dev);p=cvfs_find_device(dev);if(!p)return 0;crw_strcpy_ignoring_capacity(file,297,name);}
 return p;
}
s32 cvfs_file_exists(const char*name){
 char buffers[2][304];char*dev;char*file=buffers[1];Dev*p,*q;
 cvfs_split_device_path(buffers[0],file,name);
 if(!file[0]){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AC10,0);return 0;}
 dev=buffers[0];
 if(!dev[0]){cvfs_copy_default_device(dev);if(!dev[0]){q=0;goto missing;}}
 q=lookup(dev,file,name);
 if(!q){missing:if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AC58,0);}
 if(!q->exists){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AC38,0);return 0;}
 return q->exists(file);
}