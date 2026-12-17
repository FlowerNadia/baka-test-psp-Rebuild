typedef struct {void*data;u8 state,mode;} State;
extern State*install_menu_work_ptr;
extern void(*install_menu_state_handlers[])(void),(*install_menu_draw_handlers[])(void);
typedef struct {void* a;void*(*alloc)(u32,s32);void*b;void(*free)(void*);} Alloc;
extern Alloc game_heap_api;
extern void(*scene_api[])(void);
extern void install_menu_free_aux(void);extern void memset(void*,s32,u32);
void scene_13_14_leave(void){install_menu_free_aux();if(install_menu_work_ptr->data){game_heap_api.free(install_menu_work_ptr->data);install_menu_work_ptr->data=0;}if(install_menu_work_ptr){game_heap_api.free(install_menu_work_ptr);install_menu_work_ptr=0;}scene_api[6]();}
void scene_13_14_tick(void){install_menu_state_handlers[install_menu_work_ptr->state]();install_menu_draw_handlers[install_menu_work_ptr->mode]();}
typedef union {struct {void*a,*b,*c;} mem;u8 bytes[0x878];} Work;
extern Work savedata_work;
extern u8 system_save_live[];
void savedata_reset_work(void){u8 a,b;memset(&savedata_work,0,0x878);savedata_work.bytes[0x875]=255;savedata_work.bytes[0x868]=254;a=system_save_live[0x15ff];b=system_save_live[0x15fc];savedata_work.bytes[0x86c]=a;savedata_work.bytes[0x86d]=b;}
extern char D_00074800[],D_0002D800[];
void savedata_alloc_buffers(s32 n){savedata_work.mem.a=game_heap_api.alloc(n+(u32)D_00074800,1);savedata_work.mem.b=game_heap_api.alloc((u32)D_0002D800,1);memset(savedata_work.mem.a,0,(u32)D_00074800);memset(savedata_work.mem.b,0,(u32)D_0002D800);savedata_work.mem.c=savedata_work.mem.a;}
