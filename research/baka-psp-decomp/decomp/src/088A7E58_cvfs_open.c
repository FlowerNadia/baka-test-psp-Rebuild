typedef struct {u8 pad[16];void*(*open)(char*,s32,s32);} Dev7E;
typedef struct {Dev7E*dev;void*file;} Handle7E;
extern void (*D_08ADAD2C)(void*,char*,s32);extern void*D_08ADAD30;
extern char D_0894A9EC[],D_0894AA0C[],D_0894AA24[],D_0894AA44[],D_0894AA68[];
extern void cvfs_split_device_path(char*,char*,char*),cvfs_copy_default_device(char*),cvfs_prepend_device_if_needed(char*,char*),cvfs_clear_handle(Handle7E*),crw_strcpy_ignoring_capacity(char*,s32,char*);
extern Dev7E*cvfs_find_device(char*);
extern Handle7E*cvfs_find_free_handle(void);
Handle7E*cvfs_open(char*name,s32 mode,s32 flags){
char device[0x129],path[0x129];register Handle7E*h;Dev7E*d;Dev7E*found;register char *devicePtr;register char *pathPtr;
if(!name){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AA68,0);return 0;}
pathPtr=path;cvfs_split_device_path(device,pathPtr,name);
if(!path[0]){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AA68,0);return 0;}
h=cvfs_find_free_handle();
if(!h){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AA44,0);return 0;}
devicePtr=device;
if(!device[0]){cvfs_copy_default_device(devicePtr);if(!device[0]){d=0;goto open_device;}}
cvfs_prepend_device_if_needed(devicePtr,pathPtr);
found=cvfs_find_device(devicePtr);
if(!found){cvfs_copy_default_device(devicePtr);found=cvfs_find_device(devicePtr);if(!found){d=0;goto open_device;}crw_strcpy_ignoring_capacity(pathPtr,0x129,name);}d=found;
open_device:
h->dev=d;
if(!d){cvfs_clear_handle(h);if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AA24,0);return 0;}
if(!d->open){cvfs_clear_handle(h);if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AA0C,0);return 0;}
h->file=d->open(pathPtr,mode,flags);
if(!h->file){cvfs_clear_handle(h);if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894A9EC,0);return 0;}
return h;

}