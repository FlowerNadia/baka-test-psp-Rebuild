extern u8 board_scene_state[],game_runtime_flags[];
typedef struct {void(*p[20])(void);s32(*get)(void);void(*rest[6])(void);} Table;
extern Table D_0893C00C;
void board_cpu_route_worker_init(void);void board_free_scene_objects(void);void blc_release(void);void board_cpu_route_worker_shutdown(void);void board_reset_scene(void);
void scene_19_enter(void){board_scene_state[0x2c]=25;((void(*)(s32))D_0893C00C.p[5])(D_0893C00C.get());board_cpu_route_worker_init();}
void scene_19_leave(void){board_free_scene_objects();blc_release();board_cpu_route_worker_shutdown();if(board_scene_state[0x1a]==0)board_reset_scene();game_runtime_flags[0x15]=0;}
s32 board_group_tile_count(u8);u8*board_get_group_record(u8);s32 board_tile_owner(u8);
f32 board_group_owned_fraction(u8 a,u8 b){s32 n,i;u8 count;n=board_group_tile_count(b);count=0;for(i=0;i<n;i++){if(board_tile_owner((board_get_group_record(b)+i)[4])==a)count++;}return (f32)count/(f32)n;}
u8 board_count_group_tiles_not_owned(u8 a,u8 b){s32 n,i;u8 count;n=board_group_tile_count(b);count=0;for(i=0;i<n;i++){if(board_tile_owner((board_get_group_record(b)+i)[4])==a)count++;}return n-count;}