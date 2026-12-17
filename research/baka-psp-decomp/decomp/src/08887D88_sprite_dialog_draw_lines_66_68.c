extern void sprite_dialog_draw_piece(int,s16*,s16,int);
void sprite_dialog_draw_lines_66_68(s16 a,s16 b,int c){
s16 saved=a;
sprite_dialog_draw_piece(0x42,&a,b,c);sprite_dialog_draw_piece(0x3d,&a,b,c);sprite_dialog_draw_piece(0x43,&a,b,c);
b+=16;a=saved;
sprite_dialog_draw_piece(0x44,&a,b,c);sprite_dialog_draw_piece(0x3e,&a,b,c);sprite_dialog_draw_piece(0x16,&a,b,c);
}