typedef struct {u32 p0,p4,p8;u8 *data;u16 width,p12,format,p16,p18,start,rows,count;u32 p20,p24,p28,flags;} Tex;
extern void texture_slot_upload(void*,u32,s32);
extern void texture_upload_ram_bytes(void*,u32,s32);
extern void texture_upload_region_rows(Tex*,s32);
void texture_upload_region(Tex *t,s32 a){u32 offset=t->start*t->rows,size=t->rows*t->count;
if(t->format==4){offset>>=1;size>>=1;}else if(t->format==3){offset*=4;size*=4;}
if(t->width!=t->rows){texture_upload_region_rows(t,a);}else
{u32 flags=t->flags&1;u8*p=t->data+offset;if(flags){texture_slot_upload(p+0xc000,size,a);}else{texture_upload_ram_bytes(p,size,a);}}}