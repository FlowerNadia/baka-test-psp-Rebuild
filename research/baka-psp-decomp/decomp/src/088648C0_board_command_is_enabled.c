typedef struct {u8 prefix[20];f32 f,g;u8 tail[12];} Unit40;
extern u8*board_get_turn_info(void);extern Unit40*items_get_or_default(void*,s32);extern struct{u8 bytes[208];}board_player_table;
static inline u8 validity(u8 n){return n;}
static inline u8 unit_usable(Unit40*u){if(u->prefix[14]==255)return validity(0);if(u->prefix[12]==11)return validity(0);switch(u->prefix[12]){case 12:return 0;default:return 1;}}
u8 board_command_is_enabled(u8 a){if(a==1){u8*p=board_get_turn_info();Unit40 u=*items_get_or_default(&board_player_table,p[2]);return unit_usable(&u);}return 1;}