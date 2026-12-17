extern struct{void*pad[4];s32(*input)(s32);}pad_api;
extern void cursor_step_range(u8*,s32,u8,u8,s32);
void options_adjust_value(u8*p,u8 a,u8 b,u8 c){s32 keys=pad_api.input(0);if(c){u8 v=a;if(*p==v)v=b;*p=v;}else if(keys&0x80){cursor_step_range(p,-1,b,(u8)(a+1),1);}else if(keys&0x20)cursor_step_range(p,1,b,(u8)(a+1),1);}