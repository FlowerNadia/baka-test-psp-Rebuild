typedef struct {u8 pad[10];u8 flag;u8 pad2[13];u16 ids[4];u8 pad3[12];} Entry57;
typedef struct {u8 pad[4];u16 ids[4];u8 pad2[8];} Group57;
extern u16 *text_block_lookup_string(s32,u16);
s32 text_block_alignment_length(Entry57 *p,u8 group,u8 wanted){
u8 length=0,segment=0;u16 *text=0;s32 i;
for(i=0;i<4;i++){
u16 id=*(u16*)((u8*)p+group*20+24+i*2);
if(id<129){
text=text_block_lookup_string(0,id);
if(segment==wanted)break;
while(*text!=65535){if(*text==65534)segment++;text++;}
if(p->flag==1)segment++;
}
}
if(!text)return 0;
while(*text!=65535){text++;length++;}
return length;
}