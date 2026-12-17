typedef struct {s32 value;u8 pad4,a5,a6,a7,a8,a9;u16 aA;u8 aC,aD,aE;u8 padF[5];f32 f14,f18;u8 a1C,a1D,a1E,pad1F;u32 a20;u16 a24;} Obj623;
extern void libc_copy_bytes(void*,const void*,s32);
extern void memset(void*,s32,s32);
extern s32 board_tile_count(void),board_find_tile_by_id(s32),board_tile_owner(s32);
extern void board_player_snap_to_tile(Obj623*);
void board_player_import_core(void*a,void*b){libc_copy_bytes(a,b,20);}
void board_player_reset(Obj623*p){memset(p,0,20);p->f14=0.0f;p->f18=0.0f;p->a24=255;p->a1C=0;p->a8=1;p->a1D=0;p->a1E=0;memset(&p->a20,0,4);}
void board_player_init(Obj623*p,u8 a,u8 b){s32 n=board_find_tile_by_id(0);if(n>=board_tile_count())n=0;board_player_reset(p);p->a9=b;p->a6=n;p->a5=n;p->value=500;p->aA=5000;p->a1E=a;p->a1C=0;p->a7=2;p->aE=255;p->aC=255;p->aD=0;board_player_snap_to_tile(p);}
s32 board_player_count_owned_tiles(Obj623*p){u8 count=0;s32 n=board_tile_count(),i;for(i=0;i<n;i++)count+=board_tile_owner(i&255)==p->a1E;return count;}