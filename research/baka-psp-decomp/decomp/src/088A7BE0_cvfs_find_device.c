typedef struct {s32 id;char name[12];} Entry;extern char D_08ADAE80[];
u32 libc_cstring_length(const char*);s32 libc_strncmp(const char*,const char*,u32);
s32 cvfs_find_device(const char *s){u32 i,n=libc_cstring_length(s);Entry *p=(Entry*)(D_08ADAE80-4);for(i=0;i<32;i++){if(!libc_strncmp(s,D_08ADAE80+i*16,n))return p[i].id;}return 0;}