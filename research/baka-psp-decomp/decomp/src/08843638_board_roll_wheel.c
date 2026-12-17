extern u8 board_player_table[];
typedef struct {void *a[5];void (*seed)(s32);s32(*rand)(s32);void *b[13];s32(*clock)(void);} Callbacks;
extern Callbacks D_0893C00C;
typedef struct{u8 pad[12];u8 kind;} Info;
Info *items_get_or_default(void*,u8);
u8 board_roll_wheel(u8 id){
 u8 k=items_get_or_default(board_player_table,id)->kind;
 switch(k){
  case 0:return 1;
  case 1:return 2;case 2:return 3;case 3:return 4;case 4:return 5;case 5:return 6;
 }
 D_0893C00C.seed(D_0893C00C.clock());
 return D_0893C00C.rand(6)+1;
}