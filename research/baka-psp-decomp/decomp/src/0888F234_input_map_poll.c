extern s32 (*pad_api[])(s32);
extern s32 input_map_filter_held(void*,s32,s32,s32);
typedef struct InputHandler {s32 flags; s32 pad[4]; s32 (*callbacks[15])(void);} InputHandler;
s32 input_map_poll(InputHandler *p,s32 port) {
 s32 index; s32 pressed,repeat; s32 result;
 index=port&255;
 pressed=pad_api[4](index);
 repeat=pad_api[5](index);
 if(pressed&0x2000){result=-1;if(p->flags&0x2000)result=p->callbacks[13]();return result;}
 if(pressed&0x4000){result=-2;if(p->flags&0x4000)result=p->callbacks[14]();return result;}
 if((pressed&8)&&(p->flags&8))return p->callbacks[3]();
 if((pressed&1)&&(p->flags&1))return p->callbacks[0]();
 if(repeat&256) { if(!(p->flags&256))goto next256; return input_map_filter_held(p,index,8,256); }
next256:;
if(repeat&512) { if(!(p->flags&512))goto next512; return input_map_filter_held(p,index,9,512); }
next512:;
if(repeat&16) { if(!(p->flags&16))goto next16; return input_map_filter_held(p,index,4,16); }
next16:;
if(repeat&64) { if(!(p->flags&64))goto next64; return input_map_filter_held(p,index,6,64); }
next64:;
if(repeat&128) { if(!(p->flags&128))goto next128; return input_map_filter_held(p,index,7,128); }
next128:;
if(repeat&32) { if(!(p->flags&32))goto next32; return input_map_filter_held(p,index,5,32); }
next32:;
if(repeat&4096) { if(!(p->flags&4096))goto next4096; return input_map_filter_held(p,index,12,4096); }
next4096:;
if(repeat&16384) { if(!(p->flags&16384))goto next16384; return input_map_filter_held(p,index,14,16384); }
next16384:;
if(repeat&32768) { if(!(p->flags&32768))goto next32768; return input_map_filter_held(p,index,15,32768); }
next32768:;
if(repeat&8192) { if(!(p->flags&8192))goto next8192; return input_map_filter_held(p,index,13,8192); }
next8192:;
 return 0;
}