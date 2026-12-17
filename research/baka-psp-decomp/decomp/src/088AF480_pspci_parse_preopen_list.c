typedef struct {char *buffer;s32 count,limit,width;} Lines;
extern Lines pspci_preopen_table;
extern void *libc_copy_bytes(void*,const void*,u32);
s32 pspci_parse_preopen_list(char *out,char *text,s32 limit,u32 width){
 s32 start=0,count=0,i=0;char *dst;
 if(text[0]){dst=(char *)(limit*8+(u32)out); do {
 if(text[i]=='\\')text[i]='/';
 if(((text[i]=='\n')|(text[i]=='\r')) || text[i]==0){
 s32 len;
 char next=text[i+1];
 if(((next=='\n')|(next=='\r')) || next==0)i++;
 len=i-start;
 if((text[i-1]=='\n')|(text[i-1]=='\r'))text[i-1]=0;
 if((u32)len>width)return -1;
 libc_copy_bytes(dst,text+start,len);
 if(dst[len-1])dst[len]=0;
 dst=(char *)(width+(u32)dst+1);count++;start=i+1;if(count==limit)break;
 }
 }while(text[++i]);}
 if(!pspci_preopen_table.buffer){pspci_preopen_table.buffer=out;pspci_preopen_table.width=width;pspci_preopen_table.limit=limit;pspci_preopen_table.count=count;}
 return count;
}