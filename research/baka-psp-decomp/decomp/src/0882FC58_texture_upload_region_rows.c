typedef struct{u8 pad0[12];s32 base;u16 stride,pad12,format,swizzle,x,y,width,height;u8 pad20[12];s32 flags;}TexRegion;
extern void texture_slot_upload(s32,u32,s32);extern void texture_upload_ram_bytes(s32,u32,s32);
void texture_upload_region_rows(TexRegion*p,s32 dest){u32 bytes,line,rows,i,j,block,n;s32 swizzle=p->swizzle; s32 format=p->format;s32 w=p->width;s32 stride=p->stride;TexRegion*new_var;s32 x,offset;bytes=0;line=0;
if(swizzle==1){block=32;if(format!=4){block=format==3?4:16;}n=stride/block;rows=(s32)p->height>>3;bytes=(w/block)<<7;offset=((p->x/block)+(((s32)p->y>>3)*n))<<7;line=n<<7;}
else{rows=p->height;bytes=w;offset=p->y*stride+p->x;line=stride;{s32 next_offset=offset;if(format==4){next_offset=(u32)offset>>1;bytes=(u32)w>>1;line=(u32)stride>>1;}else if(format==3){next_offset=offset*4;bytes=w*4;line=stride*4;}offset=next_offset;}}
i=0;if(p->flags&1){u32 bias=0xc000;j=0;while(j<rows){texture_slot_upload(p->base+offset+bias,bytes,dest);j++;offset+=line;dest+=bytes;}}
else{while(i<rows){texture_upload_ram_bytes(p->base+offset,bytes,dest);i++;offset+=line;dest+=bytes;}}}
