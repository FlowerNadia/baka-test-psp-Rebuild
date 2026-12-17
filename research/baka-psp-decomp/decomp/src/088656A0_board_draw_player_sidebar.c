extern u8 board_player_table[],D_FFFFFF[],D_808080[];
u8 *board_get_turn_info(void); void *items_get_or_default(void*,s32);s32 board_player_has_any_flags(void*,s32);
void board_sidebar_draw_selection(s16*,s16,s16,s32);
void board_sidebar_draw_player(s16*,s32,s32,s32,s32);
void board_draw_player_sidebar(s16 *p) {
 s16 amount=*p; s16 highlight; f32 ratio, f1, f2; s16 x,selectedleft; s32 y; s32 alpha,white,grey,i,left,flag; s32 id;
 if(amount){
 ratio=(f32)amount/100.0f;
 f2=1.0f-ratio;
 x=(s32)(f2*30.0f)+410;
 amount=(s16)(ratio*20.0f);
 y=(s16)(*board_get_turn_info()*68-70);
 alpha=((s32)(ratio*255.0f)&65535)<<24;
 white=alpha|(s32)D_FFFFFF;
 i=*board_get_turn_info()-1;
 if(i>=0) {u8*container=board_player_table;
 grey=alpha|(s32)D_808080;left=x-amount;highlight=left+66;selectedleft=left;
 do{
 id=i;
 flag=board_player_has_any_flags(items_get_or_default(container,i),1);
 id &= 255;
 switch(flag) { case 0: alpha=grey; break; default: alpha=white; break; }

 if(i==board_get_turn_info()[2]) {
 board_sidebar_draw_selection(p,highlight,y,alpha);
 board_sidebar_draw_player(p,id,selectedleft,y,alpha);
 }else board_sidebar_draw_player(p,id,x,y,alpha);
 i--; y=(s16)(y-68);
 }while(i>=0);
 }
 }
}
