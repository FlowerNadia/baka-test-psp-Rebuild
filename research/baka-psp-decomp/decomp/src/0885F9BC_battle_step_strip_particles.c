typedef struct {u8 active;u8 pad[3];s16 x,y;} Particle;
typedef struct {u8 pad[12];u8 count,timer;u8 pad2[30];Particle items[60];} Effect;
extern Effect D_08B0FEF8;
extern void *libc_copy_bytes(void*,const void*,s32);
void battle_step_strip_particles(void){
s32 i;
if(D_08B0FEF8.timer++>=5){
D_08B0FEF8.timer=0;
if(D_08B0FEF8.count>=60)return;
D_08B0FEF8.items[D_08B0FEF8.count].active=1;
D_08B0FEF8.items[D_08B0FEF8.count].x=-24;
D_08B0FEF8.items[D_08B0FEF8.count].y=42;
D_08B0FEF8.count++;
}
for(i=0;i<D_08B0FEF8.count;i++){
D_08B0FEF8.items[i].x+=5;
if(D_08B0FEF8.items[i].x>=504){
D_08B0FEF8.items[i].active=0;
D_08B0FEF8.count--;
if(i<59){s32 size=(59-i)*8;libc_copy_bytes(&D_08B0FEF8.items[i],&D_08B0FEF8.items[i+1],size);}
}
}
}