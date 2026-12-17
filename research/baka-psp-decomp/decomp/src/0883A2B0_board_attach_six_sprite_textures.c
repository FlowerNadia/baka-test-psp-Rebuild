typedef struct {u8 pad[12];u8 *image;u8 pad10[16];u8 *palette;} Texture;
typedef struct {u8 pad[0x410];Texture *p410;u8 p414[12];Texture *p420;u8 p424[12];Texture *p430;u8 p434[12];Texture *p440;u8 p444[12];Texture *p450;u8 p454[12];Texture *p460;} Assets4;
extern Assets4 sprite_resource_table;extern u8 *board_scene_state;
extern u8 D_00041800[],D_00081800[],D_000A1800[],D_000C1800[],D_000D8800[],D_00017000[],D_00022000[];
extern void sceKernelDcacheWritebackRange(void*,u32);
void board_attach_six_sprite_textures(void){
sprite_resource_table.p430->image=board_scene_state+0x1800;
sprite_resource_table.p440->image=board_scene_state+(u32)D_00041800;
sprite_resource_table.p450->image=board_scene_state+(u32)D_00081800;
sprite_resource_table.p460->image=board_scene_state+(u32)D_000A1800;
{u8 *p=board_scene_state+0x400;
sprite_resource_table.p430->palette=board_scene_state;
sprite_resource_table.p440->palette=p;}
sprite_resource_table.p450->palette=board_scene_state+0x800;
sprite_resource_table.p460->palette=board_scene_state+0xc00;
sprite_resource_table.p420->image=board_scene_state+(u32)D_000C1800;
sprite_resource_table.p420->palette=board_scene_state+0x1000;
sprite_resource_table.p410->image=board_scene_state+(u32)D_000D8800;
sprite_resource_table.p410->palette=board_scene_state+0x1400;
sceKernelDcacheWritebackRange(board_scene_state+0x1800,0x40000);
sceKernelDcacheWritebackRange(board_scene_state+(u32)D_00041800,0x40000);
sceKernelDcacheWritebackRange(board_scene_state+(u32)D_00081800,0x20000);
sceKernelDcacheWritebackRange(board_scene_state+(u32)D_000A1800,0x20000);
sceKernelDcacheWritebackRange(board_scene_state+(u32)D_000C1800,(u32)D_00017000);
sceKernelDcacheWritebackRange(board_scene_state+(u32)D_000D8800,(u32)D_00022000);
sceKernelDcacheWritebackRange(board_scene_state,0x400);
sceKernelDcacheWritebackRange(board_scene_state+0x400,0x400);
sceKernelDcacheWritebackRange(board_scene_state+0x800,0x400);
sceKernelDcacheWritebackRange(board_scene_state+0xc00,0x400);
sceKernelDcacheWritebackRange(board_scene_state+0x1000,0x400);
sceKernelDcacheWritebackRange(board_scene_state+0x1400,0x400);
}