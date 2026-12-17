typedef struct Handle{s8 used,flag;u8 pad2[2];s32 block,size,blocks,pos,unk14,unk18;u8 entry[28];}Handle;
extern Handle mfci_slots[40];extern void(*mfci_error_callback)(void*,char*,s32);extern void*mfci_error_context;extern char D_0894F93C[],D_0894F970[],D_0894F998[];extern s32 mfci_parse_memory_spec(void*,s32*);
void*mfCiOpenEntry(s32 entry,s32 unused,s32 rw){Handle*h;s32 i,size;
if(entry<=0){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F998,0);return 0;}
if(rw!=0){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F970,0);return 0;}
s32 more;h=0;{Handle*p=mfci_slots;i=0;Handle*q=p;do{{Handle*current=q++;s8 used=p++->used;i+=5;more=i<40;if(used==0){h=current;break;}}{Handle*current=q++;s8 used=p++->used;if(used==0){h=current;break;}}{Handle*current=q++;s8 used=p++->used;if(used==0){h=current;break;}}{Handle*current=q++;s8 used=p++->used;if(used==0){h=current;break;}}{Handle*current=q++;s8 used=p++->used;if(used==0){h=current;break;}}}while(more);}
if(h==0){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F93C,0);return 0;}
h->block=0x800;mfci_parse_memory_spec(h->entry,&size);h->size=size;h->blocks=(size+h->block-1)/h->block;h->pos=0;h->unk18=0;h->unk14=0;h->flag=0;h->used=1;return h;}
