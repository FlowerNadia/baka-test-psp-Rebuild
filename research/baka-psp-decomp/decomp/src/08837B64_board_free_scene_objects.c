extern s32 game_heap_free_dispatch(s32),gmo_object_release(s32);
extern s32 board_scene_state;
extern s32 game_heap_api;
#define F(o) (*(s32*)((u8*)&board_scene_state+(o)))
#define CB (*(s32(**)(s32,s32))( (u8*)&game_heap_api+12))
void board_free_scene_objects(void){s32*p;s32 t,t2,v,i;
if(F(12)){CB(F(12),(s32)CB);F(12)=0;}
if(F(8)){CB(F(8),(s32)CB);F(8)=0;}
if(F(196)){game_heap_free_dispatch(F(196));F(196)=0;}
if(F(300)){game_heap_free_dispatch(F(300));F(300)=0;}
if(F(296)){game_heap_free_dispatch(F(296));F(296)=0;}
if(F(200)){game_heap_free_dispatch(F(200));F(200)=0;}
if(F(316))gmo_object_release(F(316));
if(F(312))gmo_object_release(F(312));
if(F(316)){t=F(316);gmo_object_release(F(316));game_heap_free_dispatch(t);F(316)=0;}
if(F(312)){t2=F(312);gmo_object_release(F(312));game_heap_free_dispatch(t2);F(312)=0;}
i=0;if(F(124)){game_heap_free_dispatch(F(124));F(124)=0;i=0;}p=&board_scene_state;do{v=*(s32*)((u8*)p+92);if(v){game_heap_free_dispatch(v);*(s32*)((u8*)p+92)=0;}i++;p++;}while(i<8);
if(F(88)){game_heap_free_dispatch(F(88));F(88)=0;}
if(F(84)){game_heap_free_dispatch(F(84));F(84)=0;}
if(F(80)){game_heap_free_dispatch(F(80));F(80)=0;}
if(F(76)){game_heap_free_dispatch(F(76));F(76)=0;}
if(F(308)){game_heap_free_dispatch(F(308));F(308)=0;}
if(F(304)){game_heap_free_dispatch(F(304));F(304)=0;}
}