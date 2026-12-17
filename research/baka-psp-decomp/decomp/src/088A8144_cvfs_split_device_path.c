extern s32 libc_cstring_length(const char*);
extern void *libc_copy_bytes(void*,const void*,s32);
extern void ascii_uppercase_inplace(char*);
void cvfs_split_device_path(char *prefix,char *path,const char *src){
s32 i,start;
if(!src)return;
for(start=0;start<297;start++){if((src[start]==':') | (src[start]==0))break;prefix[start]=src[start];}
if(src[start]==0){prefix[start]=0;libc_copy_bytes(path,prefix,libc_cstring_length(prefix)+1);prefix[0]=0;return;}
prefix[start]=0; start++;
if(start==2){prefix[0]=0;start=0;}
for(i=start;i<297;i++){if(!src[i])break;path[i-start]=src[i];}
path[i-start]=0;ascii_uppercase_inplace(prefix);
}