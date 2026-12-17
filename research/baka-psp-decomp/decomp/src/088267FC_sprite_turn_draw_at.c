typedef struct {s32 a,b,c,d;} Rec;typedef union {struct{f32 x,y,z,w;};f32 v[4];} Vec;
extern Rec sprite_resource_table[],sprite_turn_vertices[2][4],sprite_turn_local_vectors[2][4];
extern s32 sprite_active_resource;extern f32 sprite_turn_angles[2];extern u16 sprite_turn_cached_ids[2];
extern void quad_draw_y_rotated_scaled(Rec*,Rec*,Vec*,s32,f32,f32);
static inline void update(s32 a,s32 x,s32 y,s32 value){Vec pos={{0,0,0,0}};u32 offset;Rec*p;pos.v[0]=x;pos.v[1]=y;if(a<2&&sprite_turn_cached_ids[a]<(u32)sprite_resource_table[sprite_active_resource].d){offset=(u32)a*64;y=0;p=(Rec*)(offset+(u32)sprite_turn_vertices);do{p->b=value;y++;p++;}while(y<4);quad_draw_y_rotated_scaled((Rec*)((char*)offset+(u32)sprite_turn_vertices),(Rec*)((char*)offset+(u32)sprite_turn_local_vectors),&pos,0,sprite_turn_angles[a],1.0f);}}
void sprite_turn_draw_at(u8 a,u16 x,u16 y,s32 v){update(a,x,y,v);}