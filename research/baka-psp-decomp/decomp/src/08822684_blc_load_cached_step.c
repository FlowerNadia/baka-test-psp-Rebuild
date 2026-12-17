typedef struct {u8*base;u16 id,pad;u8*data,*partA,*partB;s32 unused;} Rec7;
typedef struct {Rec7 rec[17];u8*buffer;u32 pad;s8 unusedState;} Dummy7;
typedef struct {Rec7 rec[17];u8*buffer;u32 pad;u8 state,index,slot,external;} G7;
extern G7 blc_cache;
extern u16 blc_sector_table[][2];extern u32 blc_decoded_sizes[];
typedef struct {void(*p[6])(void);void(*unlock)(void);void(*lock)(void);} F7;extern F7 scene_api;
typedef struct {void*p0;void*(*alloc)(u32,s32);void*p8;void(*free)(void*);} A7;extern A7 game_heap_api;
typedef struct {void*p[7];void(*decode)(void*,void*);} C7;extern C7 D_0893C00C;
s32 blc_find_cached_id(s32);s32 blc_find_free_slot(void);s32 asset_read_and_check_step(s32,void*,u16,s32);void libc_copy_bytes(void*,void*,u32);
s32 blc_load_cached_step(s32 arg){
s32 id=arg&65535,state=blc_cache.state,slot,n,result;u32 off;u8*input,*output;Rec7*r;
switch(state){
case 0:
result=1;
if(id>=9)return result;
if(blc_find_cached_id(id)!=65535)return result;
slot=blc_find_free_slot()&65535;blc_cache.slot=slot;
if(slot==65535)return result;
scene_api.lock();
if(!blc_cache.external){blc_cache.rec[blc_cache.slot].base=game_heap_api.alloc(blc_decoded_sizes[id]+1024,1);blc_cache.buffer=game_heap_api.alloc(65536,1);}
blc_cache.rec[blc_cache.slot].id=id;blc_cache.state=result;break;
case 1:
if(asset_read_and_check_step(8,blc_cache.buffer,blc_sector_table[id][1],id)){
libc_copy_bytes(blc_cache.rec[blc_cache.slot].base,blc_cache.buffer,1024);blc_cache.state=2;blc_cache.index=0;}break;
case 2:
output=blc_cache.rec[blc_cache.slot].base+1024;
input=blc_cache.buffer+1024;
off=*(u32*)(input+4+blc_cache.index*4);
n=*(u32*)input &255;
D_0893C00C.decode(input+off,output+blc_cache.index*0x8800);
if(++blc_cache.index>=n){
r=&blc_cache.rec[blc_cache.slot];r->data=output;r->partA=output+((u32*)output)[2];n=blc_cache.external;r->partB=output+((u32*)output)[3];
result=1;if(!n){if(blc_cache.buffer){game_heap_api.free(blc_cache.buffer);blc_cache.buffer=0;}}
blc_cache.state=0;blc_cache.index=0;scene_api.unlock();return result;
}break;

}return 0;
}