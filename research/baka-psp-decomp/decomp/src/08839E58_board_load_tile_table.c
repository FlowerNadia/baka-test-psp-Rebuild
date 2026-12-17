typedef struct{u8 pad[0x80];u8 data[1];} Payload;
extern u8 board_map_data[],scenario_session[];
extern void memset(void*,s32,s32),libc_copy_bytes(void*,void*,s32);
extern u8*resource_get_slice_ptr(s32);
void board_load_tile_table(void){u8*base=board_map_data,*dst,*p,*q,*src;s32 i,j,k;memset(base,0,16);dst=base+16;memset(dst,0,0x500);i=0;{s32 fill=255;k=0;p=base;do{p[0x17]=fill;j=0;q=(u8*)(k+(s32)base);do{q[0x20]=fill;j++;q++;}while(j<4);i++;k+=20;p+=20;}while(i<64);}src=resource_get_slice_ptr((scenario_session[0x2c]+12)&255);libc_copy_bytes(base,src,16);libc_copy_bytes(dst,((Payload*)(src+16))->data,base[9]*20);}