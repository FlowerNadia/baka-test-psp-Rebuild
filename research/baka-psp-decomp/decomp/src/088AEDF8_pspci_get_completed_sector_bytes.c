extern void (*pspci_error_callback)(s32,char *,s32);
extern s32 pspci_error_context;
extern char D_0894BD60[];
static void report(char *m,s32 n){if(pspci_error_callback)pspci_error_callback(pspci_error_context,m,n);}
typedef struct {s8 pad[2];s8 type;s8 pad3[33];s32 sectors;} Handle;
s32 pspci_get_sector_size(void){return 0x800;}
s32 pspci_get_read_state(Handle *p){if(!p){report(D_0894BD60,0);return 0;}return p->type;}
s32 pspci_get_completed_sector_bytes(Handle *p){if(!p){report(D_0894BD60,0);return 0;}if(p->type==1)return p->sectors<<11;return 0;}
extern volatile s32 pspci_async_enabled;
void pspci_set_async_mode(s32 a){pspci_async_enabled=a;}