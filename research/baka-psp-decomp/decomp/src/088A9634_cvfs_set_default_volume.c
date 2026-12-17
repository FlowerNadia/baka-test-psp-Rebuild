extern void (*D_08ADAD2C)(void*,char*,s32);extern void*D_08ADAD30;extern char D_0894AFE4[],D_0894B008[],D_0894B030[];
typedef struct{u8 pad[0x60];void(*volatile set)(void*,s32,s32,s32);}Device;
extern Device*cvfs_find_device(char*);
void cvfs_set_default_volume(char*dev,char*vol){Device*d;volatile struct{s32 zero;char*name;s32 a,b,c;}v;
if(!dev){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B030,0);return;}
if(!vol){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B008,0);return;}
d=cvfs_find_device(dev);if(!d){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AFE4,0);return;}
v.name=vol;v.zero=0;v.a=0;v.b=0;v.c=0;{void(*cb)(void*,s32,s32,s32)=d->set;if(__builtin_expect(cb!=0,0))cb((void*)&v,6,0,0);}}