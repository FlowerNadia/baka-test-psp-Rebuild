extern void memset(void*,s32,s32);
void pspci_clear_handle(void*p){memset(p,0,128);}