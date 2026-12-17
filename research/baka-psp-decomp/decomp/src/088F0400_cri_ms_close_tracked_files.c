typedef struct {s32 handle;u8 pad[0x38];s32 closed;} IoSlot;
extern IoSlot *cri_ms_get_file_slot(s32);extern s32 cri_native_io_close(s32);extern void cri_report_error(s32,const char *),cri_ms_clear_change_latch(void);extern char D_08953398[];
static inline void close_slot(s32 i){IoSlot*p=cri_ms_get_file_slot(i);if(p&&p->closed!=1){if(cri_native_io_close(p->handle))cri_report_error(1,D_08953398);p->closed=1;}}
void cri_ms_close_tracked_files(void){s32 i;for(i=0;i<10;i+=5){close_slot(i);close_slot(i+1);close_slot(i+2);close_slot(i+3);close_slot(i+4);}cri_ms_clear_change_latch();}