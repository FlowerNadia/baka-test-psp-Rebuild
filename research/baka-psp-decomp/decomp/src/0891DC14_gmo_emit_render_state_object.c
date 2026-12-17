typedef union {u32 raw;struct{u32 low:12,bit:1,mid:5,n:3,z:3,top:8;}b;} Word;
typedef union {u32 raw;struct{u32 low:3,high:29;}b;} Align8;
typedef union {u32 raw;struct{u32 low:1,high:31;}b;} Align2;
typedef union {u32 raw;struct{u32 red:5,green:5,blue:5,alpha:17;}b;} Color;
static inline u32 pack(u32 v,u32 tag){Word x;x.raw=v;x.b.top=tag;return x.raw;}
typedef struct{u32 a0,a4;u8*cur,*end;u32 a10,a14;s32 flags;u32 a1c,a20,a24,mode;u32 pad[14];s32 val,first,second;} CmdCtx;
extern CmdCtx gmo_command_context;
extern u8 *gmo_command_cursor[];
extern s32 gim_texture_emit_commands(u32,void*,u32*,u32);
static inline void flush(CmdCtx*p,u8**cursor){u32 n;if(p->flags<0){n=0;if(p->end){n=p->end-p->cur;if(!gim_texture_emit_commands(p->mode,cursor,&n,65535)){if(p->mode)p->end=0;}}}}
void gmo_emit_render_state_object(void){flush(&gmo_command_context,&gmo_command_context.cur);}
typedef struct{u32 a0,flags;u32 c,d;u16 data[1];} CmdArg;
extern void gmo_emit_bezier_commands(void*,u32,u32,u32,void*,void*);
void gmo_draw_bezier_patch(s32*p,CmdArg*q){Word word;u32 cmd; s32 count;u32 n;word.raw=*p;cmd=word.raw;count=(s32)cmd>>24;n=word.b.n;void*a=q->data;u8*b=(u8*)p+16;CmdCtx*ctx=(CmdCtx*)((u8*)&gmo_command_cursor-8);u32 c=q->c,d=q->d;if(q->flags&256){word.b.bit=0;cmd=word.raw;a=0;b+=(count+n*count)*q->data[0];}word.raw=cmd;word.b.top=0;cmd=word.raw;if((u32)ctx->end<(u32)(ctx->cur+36))ctx->end=0;else gmo_emit_bezier_commands(&gmo_command_cursor,cmd,c,d,a,b);}
extern s8 gmo_blend_factor_codes[];
void gmo_emit_blend_function(void){CmdCtx*p=&gmo_command_context;if(p->flags&0x200000){s32 a=p->first,b=p->second;u32 *q=(u32*)p->cur;u8*end=p->cur+12;u32 x=pack(a?-1:0,0xe0),y=pack(b?-1:0,0xe1);s32 val=p->val;if((u32)p->end<(u32)end){p->end=0;return;}q[1]=x;q[2]=y;p->cur=end;q[0]=0xdf000000|(val<<8)|(gmo_blend_factor_codes[b]<<4)|gmo_blend_factor_codes[a];}}
void bmp_convert_rgb555_rows(void*dest,u16*src,s32 w,s32 h){Align8 a8;Align2 a2;s32 pitch,spitch;a8.raw=w+7;a8.b.low=0;pitch=a8.raw;a2.raw=w+1;a2.b.low=0;spitch=a2.raw;u8*row=(u8*)dest+pitch*(h*2-2);if(h<0){row=dest;h=-h;pitch=-pitch;}if(h>0)do{u16*s=src;u16*d=(u16*)row;if(w>0){s32 n=w;do{Color c;u16 v;c.raw=*s++;v=c.raw;*d++=(v&0x3e0)|c.b.blue|((v&31)<<10)|~0x7fff;n--;}while(n);}h--;src=(u16*)((u8*)src+spitch*2);row-=pitch*2;}while(h);}
