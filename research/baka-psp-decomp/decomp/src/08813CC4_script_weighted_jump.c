extern void *memset(void*,s32,u32);
extern u16 *script_lookup_text_with_hook(u16);
extern s32 (*scene_api[])(u32);
extern s32 (*D_0893C00C[])(s32);
typedef struct { s32 a; u16 *pc; u8 pad[4]; u8 active,d,flag; } Script3;
extern Script3 dialogue_script_state;
static inline s32 choose(u32 seed){D_0893C00C[5](scene_api[12](seed));return D_0893C00C[6](seed);}
static inline u16 *advance_pc(u16 *pc,s32 n){s32 off=n*2+6;return (u16*)((u8*)pc+off);}
void script_weighted_jump(void){
 u16 weights[16],dest[16]; u16 *p; u8 n,k; u16 val; s32 i,r;
 p=dialogue_script_state.pc+2;
 dialogue_script_state.active=1; dialogue_script_state.flag=0;
 memset(weights,0,32);memset(dest,0,32);
 n=0;k=0;val=*p;
 while(val!=65535){
 if(k>=16){n++;p=(u16*)((s32)p+2);}else{
 {if(k){val+=weights[k-1];}else{val=*p;}weights[k]=val;}
 val=*p;
 p++;
 if(val==65535)break;
 dest[k]=*p;
 n++;
 if(*p==65535)break;
 p++;n++;k++;
 }
 val=*p;
 }
 if(k && n && !(n&1)){
 val=dialogue_script_state.pc[1];
 if(!val)val=weights[k-1];
 r=choose(val);i=0;r=(u16)r;
 for(;i<k;i++){
 if(r<weights[i]){
 dialogue_script_state.pc=script_lookup_text_with_hook(dest[i]);return;
 }
 }
 }
 dialogue_script_state.pc=advance_pc(dialogue_script_state.pc,n);
}