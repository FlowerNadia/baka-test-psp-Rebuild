typedef struct {u8 max,lines,pad[2],length[24];} Info;
extern void *memset(void*,s32,u32);
u16 *glyph_copy_measure(void *arg0,u16*arg1,u16*arg2,s32 arg3,s32 arg4){
Info local;u16*dst=0;u16*src=0;u16 limit=arg3;u8 mode=arg4;Info *info=arg0;Info*p;u16 n,len;s32 next; s32 i;
dst=arg1;src=arg2;if(!arg0)info=&local;p=info;
memset(p,0,28);n=0;len=0;
if(mode==0){for(i=0;i<limit;){if(*src==65535)break;if(*src==65534){
if(p->max<len)p->max=len;
if(p->lines<21){info->length[p->lines]=len;n++;}
next=p->lines+1;p->lines=next;if((next&255)>=21)p->lines=21;
len=0;
}else len++;
i++;*dst++=*src++;
}
if(n==0){info->length[p->lines]=len;p->max=len;p->lines=1;}
else if(n!=p->lines){if(p->max<len)p->max=len;if(p->lines<21)info->length[p->lines]=len;}
}else if(mode==1){for(i=0;i<limit;){if(*src>=3480)break;i++;*dst++=*src++;p->max++;}p->lines=1;p->length[0]=p->max;}
return dst;
}