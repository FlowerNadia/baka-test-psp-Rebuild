typedef struct{u8 p[0x2c4];volatile s16 lo[8],hi[8];u8 q[0xc64-0x2e4];u8 a,b;u8 r[0xcac-0xc66];s32 x;} State;extern State dialogue_script_state;
extern void text_wrap_cursor(u8*,u8*,s32,s32),dialogue_flush_label21(void);
extern s32 label_rasterize_twenty_one(s32,s32,u8,void*);extern u8 D_08957788[];
typedef struct{u8 p[0x104];u8 lo[8],hi[8],flag[8];} Bounds;extern Bounds scenario_session;
extern void dialogue_validate_tile_sizes(u8);
void dialogue_init_tile_advances(void){s32 i;State*p;dialogue_validate_tile_sizes(0);i=0;{Bounds*src=&scenario_session;p=&dialogue_script_state;do{s32 a=src->lo[i],b=src->hi[i];p->lo[0]=a-2;p->hi[0]=b+2;i++;p=(State*)((u8*)p+2);}while(i<8);}}