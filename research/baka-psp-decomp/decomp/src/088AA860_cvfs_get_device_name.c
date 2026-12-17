typedef struct {s32 key;char name[12];} Dev;
extern Dev D_08ADAE7C[];
extern void (*D_08ADAD2C)(s32,char*,s32);
extern s32 D_08ADAD30;extern char D_0894B3C8[];
char *cvfs_get_device_name(s32 *p){s32 i,off;Dev *q,*base;if(!p){if(D_08ADAD2C)D_08ADAD2C(D_08ADAD30,D_0894B3C8,0);return 0;}base=D_08ADAE7C;q=base;for(i=0;i<32;){off=i*16;if(q->key==*p)goto found;i++;q++;
off=i*16;if(q->key==*p)goto found;i++;q++;
off=i*16;if(q->key==*p)goto found;i++;q++;
off=i*16;if(q->key==*p)goto found;i++;q++;
off=i*16;if(q->key==*p)goto found;i++;q++;
off=i*16;if(q->key==*p)goto found;i++;q++;
off=i*16;if(q->key==*p)goto found;i++;q++;
off=i*16;if(q->key==*p)goto found;i++;q++;
}off=i*16;found:{char *name=base->name;return name+off;}}