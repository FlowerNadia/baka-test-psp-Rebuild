typedef struct {char *base;s32 stride,pad;char *alternate;u32 split;s32 pad2;u32 pair[2];} EntryBA20;
extern EntryBA20 ui_digit_styles[];
s32 ui_digit_tile_uv(s32 id,u32 index) {
 EntryBA20 *p=(EntryBA20*)(((id&255)<<5)+(u32)ui_digit_styles);
 char *alternate=p->alternate;u32 split=p->split;s32 stride=p->stride;
 if(alternate) goto extended;
 if(split) goto extended;
 return (s32)(p->base+index*stride);
extended:
 if(index>=split) return (s32)(alternate+(index-split)*stride);
 {s32 offset=index*stride; s32 base=(s32)p->base; return base+offset;}
}