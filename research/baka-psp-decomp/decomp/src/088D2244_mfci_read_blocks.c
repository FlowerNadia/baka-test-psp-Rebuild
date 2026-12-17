typedef struct {u8 pad0; s8 state; u8 pad2[2];s32 block,unk8,total,pos,readbytes,request;char path[20];s32 offset,bytes;} MemFile;
extern void (*mfci_error_callback)(void*,char*,void*);
extern void *mfci_error_context;
extern char D_0894F7A4[],D_0894F878[],D_0894F89C[],D_0894F8BC[],mfci_error_buffer[];
extern void svm_lock_type_1(void),svm_unlock_type_1(void);
extern u32 libc_cstring_length(char*);
extern s32 mfci_parse_hex_digits(char*,char**,s32);
extern s32 libc_strtoul(char*,char**,s32);
extern s32 crw_sprintf_ignoring_capacity(char*,s32,char*,...);
extern void libc_copy_bytes(void*,void*,s32);
extern void *memset(void*,s32,s32);
static inline u8 *parse_data(char *path,char **cursor,s32 *length){
 u8 *data=(u8*)mfci_parse_hex_digits(path,cursor,16);
 if(**cursor)(*cursor)++;
 if(length)*length=libc_strtoul(*cursor,cursor,16);
 return data;
}
static inline u8 *get_data(char *path,s32 *length){
 char *cur;u8 *data;
 if(libc_cstring_length(path)>=18){crw_sprintf_ignoring_capacity(mfci_error_buffer,300,D_0894F7A4,path,18);if(mfci_error_callback)mfci_error_callback(mfci_error_context,mfci_error_buffer,0);}
 cur=path;data=parse_data(path,&cur,length);
 return data;
}
s32 mfci_read_blocks(MemFile*h,s32 count,u8*buf){
 s32 available,chosen,bytes,copy,length,pos,total,block,offset;u8 *data;
 if(!h){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F8BC,0);return 0;}
 if(count<0){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F89C,h);return 0;}
 if(!buf){if(mfci_error_callback)mfci_error_callback(mfci_error_context,D_0894F878,h);return 0;}
 if(!count){h->state=1;return 0;}
 if(h->state==2)return 0;
 svm_lock_type_1();pos=h->pos;total=h->total;block=h->block;h->readbytes=0;
 available=total-pos;chosen=__builtin_allegrex_min(available,count);h->request=chosen;
 bytes=chosen*block;offset=pos*block;
 if(!bytes){h->state=1;svm_unlock_type_1();return 0;}
 h->offset=offset;h->state=2;h->bytes=bytes;
 data=get_data(h->path,&length);
 copy=__builtin_allegrex_min(length-h->offset,h->bytes);
 svm_unlock_type_1();
 libc_copy_bytes(buf,data+h->offset,copy);
 if(h->bytes-copy>0)memset(buf+copy,0,h->bytes-copy);
 svm_lock_type_1();{s32 final_request=h->request; s32 final_block=h->block; s32 final_pos=h->pos;h->pos=final_pos+final_request;h->readbytes=final_request*final_block;h->state=1;}svm_unlock_type_1();return h->request;
}