typedef struct {u8 active,pad;s16 age;} Spark;
typedef struct {u8 pad[0x12];u8 tick;u8 pad13[0x41];Spark row[64][17];} Sparks;
typedef struct {u8 pad[0x14];void (*seed)(s32);s32 (*random)(s32);u8 pad1c[0x34];s32 (*get)(void);} Rng44;
extern Sparks board_sale_menu_state;extern Rng44 D_0893C00C;
void board_update_sale_row_effects(void) {
 u8 available[20];s32 i,j,k;u8 count,count2;s32 choice;
 if(++board_sale_menu_state.tick>=4){
 board_sale_menu_state.tick=0;
 for(i=0;i<64;i++){
 D_0893C00C.seed(D_0893C00C.get());
 choice=D_0893C00C.random(2);
 count2=0;
 if(choice){
 count=0;
 for(j=0;j<10;j++)if(!board_sale_menu_state.row[i][j].active)available[count++]=j;
 if(count>0){
 D_0893C00C.seed(D_0893C00C.get());
 k=available[D_0893C00C.random(count)];
 board_sale_menu_state.row[i][k].age=0;board_sale_menu_state.row[i][k].active=1;
 }
 }else{
 for(j=0;j<7;j++)if(!board_sale_menu_state.row[i][j+10].active)available[count2++]=j;
 if(count2>0){
 D_0893C00C.seed(D_0893C00C.get());
 k=available[D_0893C00C.random(count2)];
 board_sale_menu_state.row[i][k+10].age=0;board_sale_menu_state.row[i][k+10].active=1;
 }
 }
 }
 }
 for(i=0;i<64;i++){
 for(j=0;j<10;j++)if(board_sale_menu_state.row[i][j].active){
 if((board_sale_menu_state.row[i][j].age+=3)>=128){board_sale_menu_state.row[i][j].age=0;board_sale_menu_state.row[i][j].active=0;}
 }
 for(j=0;j<7;j++)if(board_sale_menu_state.row[i][j+10].active){
 if((board_sale_menu_state.row[i][j+10].age+=3)>=128){board_sale_menu_state.row[i][j+10].age=0;board_sale_menu_state.row[i][j+10].active=0;}
 }
 }
}