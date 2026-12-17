extern s8 pspci_directory[],D_0894BD98[];
extern u32 libc_cstring_length(s8*);
extern void libc_copy_cstring_padded(s8*,s8*,u32);
void pspci_set_directory(s8*p){u32 n;if(!p){pspci_directory[0]=0;return;} {if((p[0]!='/')&(p[0]!='\\')){__builtin_memcpy(pspci_directory,D_0894BD98,2);}else pspci_directory[0]=0;n=libc_cstring_length(p)+1;if(n>257)n=257;libc_copy_cstring_padded(pspci_directory,p,n);}}