typedef struct{u8 p[0x2c4];s16 lo[8],hi[8];u8 q[0xc64-0x2e4];u8 a,b;u8 r[0xcac-0xc66];s32 x;} State;extern State dialogue_script_state;
extern void text_wrap_cursor(u8*,u8*,s32,s32),dialogue_flush_label21(void);
extern s32 label_rasterize_twenty_one(s32,s32,u8,void*);extern u8 D_08957788[];
void choice_set_text_cursor(u8 a,u8 b){dialogue_script_state.a=a;dialogue_script_state.b=b;text_wrap_cursor(&dialogue_script_state.a,&dialogue_script_state.b,20,5);}
s32 dialogue_render_label21(s32 a,u8 b){s32 r=label_rasterize_twenty_one(a,dialogue_script_state.x,b,D_08957788+0xf0);dialogue_flush_label21();return r;}
typedef struct{u8 p[0x104];u8 lo[8],hi[8],flag[8];} Bounds;extern Bounds scenario_session;
void dialogue_validate_tile_sizes(u8 reset){s32 i;if(reset){for(i=0;i<8;i++){scenario_session.lo[i]=18;scenario_session.hi[i]=18;scenario_session.flag[i]=0;}}else{for(i=0;i<8;i++){u8 a=scenario_session.lo[i],b=scenario_session.hi[i];if(a<8||a>36)scenario_session.lo[i]=18;if(b<8||b>36)scenario_session.hi[i]=18;}}}
void dialogue_init_tile_advances(void){s32 i=0;State*p=&dialogue_script_state;dialogue_validate_tile_sizes(0);do{u8 a=scenario_session.lo[i],b=scenario_session.hi[i];p->lo[0]=a-2;p->hi[0]=b+2;i++;p=(State*)((u8*)p+2);}while(i<8);}