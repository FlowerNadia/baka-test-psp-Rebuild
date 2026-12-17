typedef enum {STATUS_IDLE,STATUS_DONE,STATUS_BUSY} AnimStatus;
typedef struct {u8 pad[13];s8 fieldD;u8 padE[4];u8 busy;} Anim;
extern s32 card_use_pick_tile_step(Anim*,u8);extern s32 card_use_tile_effect_tick(Anim*);
AnimStatus card_use_pick_tile_with_effect_tick(Anim*p,u8 k){s32 result=0;if(p->busy==0){result=card_use_pick_tile_step(p,k);if(result==1){p->fieldD=0;p->busy=1;result=0;}else if(result==2)return STATUS_BUSY;}else if(card_use_tile_effect_tick(p)){p->busy=0;result=1;}return (AnimStatus)result;}