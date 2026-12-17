s16 save_checksum16(void*,s32); void memset(void*,s32,void*); void libc_copy_bytes(void*,void*,s32);
extern u8 D_00072800[]; typedef struct {s32 id; u8 pad[0x48]; s16 sum,check;} Rec; extern s32 savedata_work; extern u8 save_slot_cache[];
void save_init_empty_slots(u8 a) {
u8 *base=*(u8**)((u8*)&savedata_work+8);
u8 *large=base+0x4000;
u8 *small=base+0x2000;
Rec *p; u8 *q; s32 off; s32 i; s16 c;
if(a) memset(small,0,D_00072800);
i=0; p=(Rec*)small;
do { *(s32*)large=-1; ((Rec*)small)[i].id=-1;
c=save_checksum16(large,0x11fe);
*(s16*)(large+0x11fe)=c; ((Rec*)small)[i].sum=c;
((Rec*)small)[i].check=save_checksum16(small+i*0x50,0x4e);
large+=0x1200;i++;
}while(i<100);
libc_copy_bytes(save_slot_cache,small,0x1f40);
}
