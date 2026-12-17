typedef struct {u8 pad[12];u16 c,e;u8 p[22];u16 v26;u8 tail[88];} Rec128;
extern Rec128 D_0896AC30[];
typedef struct {u16 id;u8 pad[54];} Item56;
typedef struct {u8 pad[22];u16 count;Item56 *items;u16 (*data)[2];} Rec32;
extern Rec32 D_089722A0[];
s32 slot_record_image_id(s32 a,s32 b){b&=65535;a&=255;Rec32*p;
if(a==1)goto identity;
if(a>=7)return 65535;
p=&D_089722A0[a];
switch(b<(s32)p->count){default:goto found;case 0:return 65535;}
identity:return b;
found:return p->items[b].id;}