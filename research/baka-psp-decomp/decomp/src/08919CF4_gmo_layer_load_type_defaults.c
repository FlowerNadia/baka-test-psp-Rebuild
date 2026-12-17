typedef struct PoolBlock {struct PoolBlock *next;u16 refs, mask;u8 *end,*cursor;} PoolBlock;
extern PoolBlock *D_08AEA598[3];
extern void *(*D_08963038[3])(u32);
void *gmo_pool_alloc(s32 pool,u32 size){void *result=0;if(size){PoolBlock*n=D_08AEA598[pool];if(n){size=(size+n->mask)&~n->mask;result=n->cursor;if(n->cursor+size<=n->end){n->cursor+=size;n->refs++;return result;}}result=D_08963038[pool](size);}return result;}
void gmo_layer_set_uv_transform(s32*a,s32*b){if(a){if(b){a[16]=b[0];a[2]|=1;a[17]=b[1];a[18]=b[2];a[19]=b[3];}else a[2]=__builtin_allegrex_ins(a[2],0,0,1);}}
typedef struct {s32 v[16];} Matrix64;
extern void *gmo_alloc_pool0(u32);extern void gmo_free_pool0(void*);
void gmo_layer_set_texture_mapping_matrix(Matrix64**a,Matrix64*b){if(a){if(b){Matrix64*p=a[15];if(!p){p=gmo_alloc_pool0(64);a[15]=p;}if(p)*p=*b;}else{gmo_free_pool0(a[15]);a[15]=0;}}}
extern char D_08956C18[];
void gmo_layer_load_type_defaults(s32*a){s32*p=(s32*)(D_08956C18-0x1040+(a[3]<<5));a[11]=p[0];a[13]=p[1];a[12]=p[2];a[5]=p[3];a[6]=p[4];a[7]=p[5];a[9]=p[6];a[10]=p[7];}