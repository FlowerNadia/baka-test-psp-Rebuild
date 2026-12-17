typedef struct {s8 active,closed;u8 mode;u8 pad[53];s32 fd;} FileLocal;
extern void pspci_wait_for_read(FileLocal *);
extern int sceIoClose(int);
extern void adx_log_mode_zero(char *,...);
extern char D_0894BB3C[],D_0894BD9C[];
extern void *memset(void *,int,u32);
static inline s32 close_checked(s32 fd){s32 r=sceIoClose(fd);if(r!=0){adx_log_mode_zero(D_0894BB3C,r);if(r==(s32)0x80020323)return -1;}return r;}
void pspci_close(FileLocal*p){if(p){if(p->mode>=2)pspci_wait_for_read(p);if(!p->closed){if(close_checked(p->fd)<0)adx_log_mode_zero(D_0894BD9C);}p->active=0;memset(p,0,128);}}