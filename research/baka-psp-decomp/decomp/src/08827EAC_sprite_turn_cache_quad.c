typedef struct{u16 w,h;u32 pad;} Size;
typedef struct{void*p;Size*sizes;u32*coords;u32 count;} Atlas;
typedef struct{u32 xy;u32 p4,p8;u16 c,d;} UV;
typedef struct{f32 x,y,z,w;} Vertex;
extern Atlas sprite_resource_table[];extern s32 sprite_active_resource;
extern UV sprite_turn_vertices[2][4];extern Vertex sprite_turn_local_vectors[2][4];extern u16 sprite_turn_cached_ids[];
void sprite_turn_cache_quad(s32 a,s32 b){s32 n=a&255;s32 id=b&65535;if(n<2){Atlas*t=&sprite_resource_table[sprite_active_resource];u32 count=t->count;s32 valid=(u32)id<count;u16 *cached=(u16*)((u32)n*2+(u32)sprite_turn_cached_ids);if(valid){if(*cached==id)return;goto render;}else{*cached=count;return;}render:{u32 packed=t->coords[id];u16 x=(u16)(packed&0xffff);u16 y=(u16)((packed&0xffff0000)>>16);Size*sz=&t->sizes[id];u16 width=sz->w;u16 height=sz->h;s32 i;s32 halfw,halfh;
sprite_turn_vertices[n][0].xy=x|(y<<16);sprite_turn_vertices[n][1].xy=x|((y+height)<<16);sprite_turn_vertices[n][2].xy=(x+width)|(y<<16);sprite_turn_vertices[n][3].xy=(x+width)|((y+height)<<16);
for(i=0;i<4;i++){sprite_turn_vertices[n][i].c=65535;sprite_turn_vertices[n][i].d=0;}halfw=(u16)(width>>1);halfh=(u16)(height>>1);
sprite_turn_local_vectors[n][1].x=(f32)-halfw;sprite_turn_local_vectors[n][0].x=(f32)-halfw;sprite_turn_local_vectors[n][3].x=(f32)halfw;sprite_turn_local_vectors[n][2].x=(f32)halfw;
sprite_turn_local_vectors[n][2].y=(f32)-halfh;sprite_turn_local_vectors[n][3].y=(f32)halfh;sprite_turn_local_vectors[n][0].y=(f32)-halfh;sprite_turn_local_vectors[n][1].y=(f32)halfh;
for(i=0;i<4;i++){sprite_turn_local_vectors[n][i].z=1.0f;sprite_turn_local_vectors[n][i].w=1.0f;}*cached=id;}}}