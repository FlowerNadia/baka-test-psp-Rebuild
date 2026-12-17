typedef struct {s8 active,flag;u8 pad[2];s32 unit,size,blocks,pos,unk14,unk18;char name[28];} MfSlot;
extern MfSlot mfci_slots[40];
extern char mfci_error_buffer[],D_0894F7A4[],D_0894F7E4[],D_0894F814[],D_0894F838[];
extern void (*mfci_error_callback)(s32,const char*,s32);
extern s32 mfci_error_context;
extern void crw_strcpy_ignoring_capacity(char*,s32,const char*);
extern u32 libc_cstring_length(const char*);
extern s32 mfci_parse_hex_digits(char*,char**,s32);
extern s32 libc_strtoul(char*,char**,s32);
extern s32 crw_sprintf_ignoring_capacity(char*,s32,const char*,...);
static __inline__ void parse_mf(char **cursor,s32 *out){if((s32)out)*out=libc_strtoul(*cursor,cursor,16);}
static __inline__ s32 parse_header(char *name,s32*out,MfSlot*record){struct{s32 value;char*cur;}w; s32 *parsed=(s32*)((u32)&w.value & ~3u);
 if(libc_cstring_length(name)>=18){
 crw_sprintf_ignoring_capacity(mfci_error_buffer,300,D_0894F7A4,name,18);
 if(mfci_error_callback)mfci_error_callback(mfci_error_context,mfci_error_buffer,0);
 }
 w.cur=name;
 s32 result=mfci_parse_hex_digits(name,&w.cur,16);
 if(*w.cur)w.cur++;
 parse_mf(&w.cur,parsed);
 s32 divisor=record->unit;*out=w.value;return divisor;
}
MfSlot *mfCiOpen(char *name,s32 ignored,s32 rw){
 MfSlot *slot,*p; s32 i;
 if(!name){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F838,0);return 0;}
 if(rw){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F814,0);return 0;}
 slot=0;
 s32 more;{MfSlot*p=mfci_slots;i=0;MfSlot*q=p;do{{MfSlot*current=q++;s8 used=p++->active;i+=5;more=i<40;if(used==0){slot=current;break;}}{MfSlot*current=q++;s8 used=p++->active;if(used==0){slot=current;break;}}{MfSlot*current=q++;s8 used=p++->active;if(used==0){slot=current;break;}}{MfSlot*current=q++;s8 used=p++->active;if(used==0){slot=current;break;}}{MfSlot*current=q++;s8 used=p++->active;if(used==0){slot=current;break;}}}while(more);}
 if(!slot){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F7E4,0);return 0;}
 crw_strcpy_ignoring_capacity(slot->name,18,name);
 slot->unit=2048;
 s32 divisor=parse_header(slot->name,&slot->size,slot);
 slot->blocks=(slot->size+divisor-1)/divisor;
 slot->active=1;slot->pos=0;slot->unk18=0;slot->unk14=0;slot->flag=0;
 return slot;
}
