typedef struct {u8 p[0x58];s32 (*remove)(char*);} Device;
extern void cvfs_split_device_path(char*,char*,const char*);
extern void cvfs_copy_default_device(char*);
extern void cvfs_prepend_device_if_needed(char*,char*);
extern Device *cvfs_find_device(char*);
extern void crw_strcpy_ignoring_capacity(char*,s32,const char*);
extern void (*D_08ADAD2C)(s32,const char*,s32);
extern s32 D_08ADAD30;
extern char D_0894AD70[],D_0894AD90[],D_0894ADB4[];
s32 cvfs_delete_file(const char *name) {
char devname[0x129],file[0x129];Device *d,*selected;register char *dp;register char *fp;
if(!name){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894ADB4,0);return -1;}
fp=file;cvfs_split_device_path(devname,fp,name);
if(!file[0]){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894ADB4,0);return -1;}
dp=devname;
if(!devname[0]){cvfs_copy_default_device(dp);if(!devname[0]){selected=0;goto missing;}}
cvfs_prepend_device_if_needed(dp,fp);d=cvfs_find_device(dp);
if(d)goto ready;
cvfs_copy_default_device(dp);d=cvfs_find_device(dp);selected=0;
if(d){crw_strcpy_ignoring_capacity(fp,0x129,name);
ready:selected=d;if(d)goto invoke;}
missing:if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AD90,0);
invoke:if(selected->remove)return selected->remove(fp);
if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AD70,0);
return -1;}