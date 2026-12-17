typedef struct FsDev { char pad[0x5c]; int (*size)(char*,void*); } FsDev;
extern void cvfs_split_device_path(char*,char*,const char*);
extern void cvfs_copy_default_device(char*);
extern void cvfs_prepend_device_if_needed(char*,char*);
extern FsDev *cvfs_find_device(char*);
extern void crw_strcpy_ignoring_capacity(char*,int,const char*);
extern void (*D_08ADAD2C)(int,const char*,int);
extern int D_08ADAD30;
extern char D_0894AAF4[],D_0894AB1C[],D_0894AB3C[];

static inline __attribute__((always_inline)) int work(char*device,char*path,const char*name,void*out){FsDev*d,*v;
 if(!device[0]) {cvfs_copy_default_device(device); if(!device[0]) {v=0;goto missing;} }
 cvfs_prepend_device_if_needed(device,path);
 d=cvfs_find_device(device);
 if(!d) {
 cvfs_copy_default_device(device); d=cvfs_find_device(device);
 if(!d) {v=0;goto missing;}
 crw_strcpy_ignoring_capacity(path,0x129,name);
 }
 v=d;
 if(!d) { missing: if(D_08ADAD2C) D_08ADAD2C(D_08ADAD30,D_0894AB3C,0); }
 if(!v->size) {if(D_08ADAD2C) D_08ADAD2C(D_08ADAD30,D_0894AB1C,0);return 0;}
 return v->size(path,out);
}
int cvFsGetFileSizeEx(u32 rawname, void *out) {
 char device[0x130], path[0x130]; FsDev *d,*v;const char *name=(const char*)rawname;
 if(!name) goto bad;
 cvfs_split_device_path(device,path,name);
 if(!path[0]) { bad: if(D_08ADAD2C) D_08ADAD2C(D_08ADAD30,D_0894AAF4,0); return 0; }
 return work(device,path,name,out);
}
