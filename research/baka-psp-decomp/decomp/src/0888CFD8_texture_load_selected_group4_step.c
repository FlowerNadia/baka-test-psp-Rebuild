extern s32 texture_load_group4_step(u16, void *, s32, void *);
extern s32 asset_group4_descriptors, asset_load_state;
s32 texture_load_selected_group4_step(s32 a) {
 switch(texture_load_group4_step(*(u16*)((char*)&asset_load_state+10), (void*)((*(u8*)((char*)&asset_load_state+7)*48)+(u32)&asset_group4_descriptors),a,&asset_group4_descriptors)){case 0:return 0;default:return 1;}
}