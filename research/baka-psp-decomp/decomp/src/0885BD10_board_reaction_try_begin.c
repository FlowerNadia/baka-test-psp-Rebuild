typedef struct RngBD10 {void *p[5];void(*seed)(s32);s32(*range)(s32);void *q[13];s32(*get)(void);} RngBD10;
typedef struct AllocBD10 {void *p;void *(*alloc)(s32,s32);} AllocBD10;
extern RngBD10 D_0893C00C;
extern AllocBD10 game_heap_api;
extern u8 board_reaction_chance_by_index[];
typedef struct StateBD10 {u8 pad0[2],a,b;u8 pad4[20];u16 x,y;u8 pad1c[7],flag;u8 pad24[4],c,pad29;u16 timer;u8 block1[12],block2[12];u8 pad44[8];void *ptr1,*ptr2;u8 tail[4];} StateBD10;
extern StateBD10 board_reaction_state;
extern char D_002BE000[];
extern void board_reaction_reset(void),slots_init_with_bank_base(s32,s32,void*,s32),board_dialogue_init_slot_wave(void*,s32);
s32 board_reaction_try_begin(u8 a,u8 b,u8 c){
 void *p;
 if(a<10 && b<85){
 board_reaction_reset();
 board_reaction_state.c=c;board_reaction_state.a=a;board_reaction_state.b=b;board_reaction_state.flag=0;
 D_0893C00C.seed(D_0893C00C.get()+a+b);
 if((u8)D_0893C00C.range(100)<board_reaction_chance_by_index[b]){
 p=game_heap_api.alloc((s32)D_002BE000,1);
 board_reaction_state.ptr1=p;board_reaction_state.ptr2=p;
 slots_init_with_bank_base(17,0,p,1);
 board_dialogue_init_slot_wave(board_reaction_state.block1,1);board_dialogue_init_slot_wave(board_reaction_state.block2,1);
 board_reaction_state.y=255;board_reaction_state.x=255;board_reaction_state.timer=90;
 return 1;
 }}
 return 0;
}