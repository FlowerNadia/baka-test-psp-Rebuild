typedef struct{u8 p0[8];u8 state,bank;u8 pa[2];s16 c,e;u8 p10[0x14];u16 id,id2,slots[2];u8 p2c[2];u8 flag,result;u8 p30[4];s32 bits;u8 p38[0x48];} Record;
extern Record D_0896AC30[];
extern s16 slot_record_image_id(s32,s32);
extern void slot_buffer_store(s32,s32,s32),texture_upload_region(s32,s32),texture_upload_palette(s32,s32);
extern s8 slot_record_character_id(s32);
void slot_upload_and_select_image(s32 a,s32 b,s32 c,s32 d){s32 i=a&255;s32 id=d&65535;s16 val=slot_record_image_id(i,id);Record*p=&D_0896AC30[i];slot_buffer_store(i,(p->bank^1)&255,c+0x400);texture_upload_region(b,c+0x1800);texture_upload_palette(b,c);p->bank^=1;{s32 bank=p->bank;p->e=val;p->c=val;p->id2=id;{u16 saved=p->id2;p->id=id;{s32 bits=256;D_0896AC30[i].slots[bank]=saved;p->bits=bits;}p->state=0;p->flag=0;p->result=slot_record_character_id(i);}}}