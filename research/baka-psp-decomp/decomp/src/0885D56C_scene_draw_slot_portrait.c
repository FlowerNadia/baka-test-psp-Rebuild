extern void slot_draw_crossfade_at(s32,s32,s32,s32,s32);
void scene_draw_slot_portrait(u8 n){
 if(n==0 || n==5)
 slot_draw_crossfade_at(n,n==0?264:-40,n==0?-40:64,0,0);
}