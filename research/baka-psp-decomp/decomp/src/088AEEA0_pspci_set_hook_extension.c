extern volatile s32 pspci_suffix_open_hook,pspci_ms_open_hook;
extern char pspci_hook_extension[8];
extern u32 libc_cstring_length(const char *);
extern char *libc_copy_bytes(char *,const char *,u32);
void pspci_set_extension_open_hook(s32 a) {pspci_suffix_open_hook=a;}
void pspci_set_ms_open_hook(s32 a) {pspci_ms_open_hook=a;}
void pspci_set_hook_extension(const char *a) { if(a) {u32 n=libc_cstring_length(a);if((n-1)<4) {libc_copy_bytes(pspci_hook_extension,a,n+1);if(pspci_hook_extension[0]=='.')return;}} pspci_hook_extension[0]=0; }
extern void (*pspci_error_callback)(s32,char *,s32);
extern s32 pspci_error_context;
extern char D_0894BD60[];
static inline void report(char *m,s32 n){if(pspci_error_callback)pspci_error_callback(pspci_error_context,m,n);}
typedef struct {u8 pad[0x14];s32 value;} Handle5;
s32 pspci_tell_sectors(Handle5 *p){if(!p){report(D_0894BD60,0);return 0;}return p->value;}