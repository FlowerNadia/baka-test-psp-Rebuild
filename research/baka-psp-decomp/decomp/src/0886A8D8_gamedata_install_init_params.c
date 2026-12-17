extern void memset(void*,s32,s32);
extern void psp_utility_init_header(void*,s32);
extern void libc_copy_cstring_padded(void*,const void*,s32);
extern u8 install_title_utf8[],install_data_label_utf8[],install_detail_utf8[],install_game_id[],install_directory_name[];
typedef struct {u8 pad[0x30];s32 mode;u8 game[16];u8 save[20];u8 title[128];u8 subtitle[128];u8 detail[1024];u8 type;u8 tail[63];} SaveBlock;
extern SaveBlock gamedata_install_params;
s32 gamedata_install_init_params(void){
memset(&gamedata_install_params,0,0x598);psp_utility_init_header(&gamedata_install_params,0x598);
gamedata_install_params.mode=1;gamedata_install_params.type=5;
libc_copy_cstring_padded(gamedata_install_params.game,install_game_id,12);
libc_copy_cstring_padded(gamedata_install_params.save,install_directory_name,19);
gamedata_install_params.game[12]=0;gamedata_install_params.save[19]=0;
libc_copy_cstring_padded(gamedata_install_params.title,install_title_utf8,127);
libc_copy_cstring_padded(gamedata_install_params.subtitle,install_data_label_utf8,127);
libc_copy_cstring_padded(gamedata_install_params.detail,install_detail_utf8,1023);return 1;
}