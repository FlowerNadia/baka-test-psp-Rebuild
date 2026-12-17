typedef struct {u8 pad[0x18]; void (*end)(void); void (*begin)(void);} LockDA;
typedef struct {u8 pad[0x1c]; void (*copy)(void*,void*);} CopyDA;
typedef struct {u8 pad[0x380]; u8 *dst; u32 *src; u8 p388[8]; u8 index, other; u8 p392[10]; u8 state; u8 p39d[0x27]; u32 stride;} StateDA;
typedef struct {u8 pad[0x10]; u32 stride; u8 tail[12];} RecDA;
extern LockDA scene_api; extern CopyDA D_0893C00C; extern StateDA D_0896AC30; extern RecDA D_089722A0[];
s32 slot_read_asset_step(s32,void*,s32); void libc_copy_bytes(void*,void*,s32);
u8 slot_read_and_decode_image_step(u8 id,u8 *src,u8 *dst,u16 mode) {
 scene_api.begin();
 if(D_0896AC30.state == 0) {
 if(slot_read_asset_step(id,src,mode)) {
 D_0896AC30.src=(u32*)(src+0x1800);
 D_0896AC30.index=0; D_0896AC30.other=0;
 D_0896AC30.stride=D_089722A0[id].stride;
 D_0896AC30.dst=dst+0x1800;
 D_0896AC30.state=1;
 }
 scene_api.begin(); return 0;
 } else if(D_0896AC30.state == 1) {
 D_0893C00C.copy((u8*)D_0896AC30.src+(D_0896AC30.src+1)[D_0896AC30.index],D_0896AC30.dst);
 D_0896AC30.dst+=D_0896AC30.stride;
 if(++D_0896AC30.index < D_0896AC30.src[0]) {
 D_0896AC30.state=0; scene_api.begin(); return 0;
 }
 libc_copy_bytes(dst,src,0x1800); scene_api.end(); return 1;
 } else { D_0896AC30.state=0; scene_api.end(); return 1;
 }
}