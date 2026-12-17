typedef struct {u8 p[0x35];u8 last,count;u8 p37[5];u16 values[4];u8 ids[4];u8 reverse[9];} QueueState;
extern QueueState setup_scene_state;
extern void setup_reset_character_sprite_frame(u8);
extern void setup_set_character_animation(u8,s32);
void setup_undo_character(void){u8 n;setup_scene_state.count--;n=setup_scene_state.ids[setup_scene_state.count];setup_scene_state.reverse[n]=255;setup_reset_character_sprite_frame(n);setup_set_character_animation(n,0);setup_scene_state.last=n;setup_scene_state.ids[setup_scene_state.count]=255;setup_scene_state.values[setup_scene_state.count]=0;}