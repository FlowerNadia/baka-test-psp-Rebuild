typedef struct {u16 entries[4][32];u16 state;u8 bank,count,mode;u8 pad[27];} MenuState;
extern MenuState text_capture_state;extern u8 snapshot_menu_state[];extern u8 snapshot_slot_banks[];extern void*asset_shared_scratch;
extern void text_preview_render_texture(u8,u8,s32);extern void sceKernelDcacheWritebackRange(void*,u32);
void snapshot_set_preview_mode(u8 a){if(a>=2)a=0;text_capture_state.mode=a;}
void text_preview_refresh_pair(void){s32 i;for(i=0;i<2;i++)text_preview_render_texture(i,snapshot_menu_state[i+14],0);sceKernelDcacheWritebackRange(asset_shared_scratch,0x10000);}
void* snapshot_slot_available(u8 a,u8 b){if(a<2&&b<3&&snapshot_menu_state[a*4+b+4]==1&&snapshot_slot_banks[a*0x3800+b*0xe00+0xdfd]==1)return (void*)1;else return (void*)0;}
void text_capture_append_glyph(u16 a){MenuState*p=&text_capture_state;if(p->state==3&&(a==65535||a<0xd98)&&p->count<20){s32 count=p->count;u16*dest=(u16*)((u8*)p+((p->bank<<6)+(count*2)));count++;*dest=a;p->count=count;}}