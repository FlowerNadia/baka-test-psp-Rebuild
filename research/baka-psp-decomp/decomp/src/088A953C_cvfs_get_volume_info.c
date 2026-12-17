typedef struct Dev {char pad[0x60];int cb;} Dev;
extern Dev *cvfs_find_device(char*);
extern void (*D_08ADAD2C)(int,char*,int);
extern int D_08ADAD30;
extern char D_0894AF64[],D_0894AF8C[],D_0894AFB8[];
int cvfs_get_volume_info(char *name,char *volume,void*info){
Dev*d;struct {int a,b,c,d,e;} p;
if(!name){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AFB8,0);return -1;}
if(!volume){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AF8C,0);return -1;}
d=cvfs_find_device(name);
if(!d){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AF64,0);return -1;}
p.a=0;p.b=(int)volume;p.c=(int)info;p.d=0;p.e=0;
if(!d->cb)return -1;
return ((int (*)(void*,int,int,int))d->cb)(&p,5,0,0);
}