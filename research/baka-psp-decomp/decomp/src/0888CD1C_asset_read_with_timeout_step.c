typedef struct {u32 pad[6];void(*finish)(void);void(*lock)(void);} CB6;
typedef struct {u32 pad[8];void(*start)(s32,s32,s32,s32);u32 gap;s32(*poll)(void);void(*cancel)(void);} CB6B;
typedef struct {u8 pad[3];u8 state;} St6;
extern CB6 scene_api;
extern CB6B asset_file_callbacks;
extern St6 asset_load_state;
extern s32 asset_read_poll_count;
u8 asset_read_with_timeout_step(s32 a,s32 b,s32 c,s32 d){
 scene_api.lock();
 if(asset_load_state.state==0){
 asset_file_callbacks.start(a,b,c,d);asset_read_poll_count=0;asset_load_state.state++;
 }else if(asset_load_state.state==1){
 asset_read_poll_count++;
 if(asset_read_poll_count<256){
 if(asset_file_callbacks.poll()){
 asset_load_state.state=0;asset_read_poll_count=0;scene_api.finish();return 1;
 }
 }else{
 asset_load_state.state=0;asset_file_callbacks.cancel();scene_api.lock();return 0;
 }
 }
 scene_api.lock();return 0;
}