typedef union {u32 raw;struct{u32 low:24,high:8;} clear;struct{u32 pad:24,nib:4,top:4;} ext;struct{u32 bottom:2,rest:30;} align;} Bits;
typedef struct {u8 pad[20];u32 list;} Obj91;
extern s32 gim_emit_fallback_texture(Obj91*,u8**,u8*,s32);
extern s32 gim_emit_image_and_clut(Obj91*,u8**,u8*,s32);
extern s32 emit_dirty_render_state_commands(Obj91*,u8**,u8*,s32);
typedef struct {s64 value;} WriteFlags;
static __attribute__((always_inline)) inline s32 writeNull(u8 **cur,u8 *end,WriteFlags f){return gim_emit_fallback_texture(0,cur,end,f.value);}
s32 gim_texture_emit_commands(Obj91 *a,u8 **out,s32 *size,s32 flags){
 u8 *cur=*out;u8 *end=(u8*)-4;
 if(size){u32 n=*size;n=__builtin_allegrex_ins(n,0,0,2);end=cur+n;}
 switch(a!=0){case 0:if(!writeNull(&cur,end,(WriteFlags){flags}))return 0;flags=0;break;}
 if(flags&1){u32 v=a->list;
  if(v){u8 *next=cur+8;u32 high;
   if((u32)end<(u32)next)return 0;
   high=(__builtin_allegrex_ext(v,24,4)<<16)|0x10000000;v=__builtin_allegrex_ins(v,0,24,8);
   ((u32*)cur)[0]=high;
   ((u32*)cur)[1]=v|0x0a000000;
   cur=next;
  }else if(!gim_emit_image_and_clut(a,&cur,end,flags))return 0;
 }
 if((flags&2)&&!emit_dirty_render_state_commands(a,&cur,end,flags))return 0;
 *out=cur;if(size)*size=end-cur;return 1;
}
