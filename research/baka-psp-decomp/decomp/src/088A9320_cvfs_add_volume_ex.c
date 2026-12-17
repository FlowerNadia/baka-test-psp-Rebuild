typedef struct Dev {char pad[0x60];int cb;} Dev;
extern Dev *cvfs_find_device(char*);
extern void (*D_08ADAD2C)(int,char*,int);
extern int D_08ADAD30;
extern char D_0894AE54[],D_0894AE78[],D_0894AEA0[],D_0894AEC8[];
int cvfs_add_volume_ex(char *name,char *volume,void *image,int arg){
Dev*d;struct {int a,b,c,d,e;} p;
if(!name){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AEC8,0);return -1;}
if(!volume){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AEA0,0);return -1;}
if(!image){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AE78,0);return -1;}
d=cvfs_find_device(name);
if(!d){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894AE54,0);return -1;}
p.a=(int)image;p.b=(int)volume;p.c=arg;p.d=0;p.e=0;
if(!d->cb)return -1;
return ((int (*)(void*,int,int,int))d->cb)(&p,2,0,0);
}