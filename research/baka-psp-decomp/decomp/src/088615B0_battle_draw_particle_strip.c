typedef struct {s16 x,y,z,w;} Item6;
typedef struct {u8 pad0[5];u8 flip;u8 pad6[2];s16 alpha;u8 padA[2];u8 count;u8 padD[13];s16 mult;u8 pad1C[20];Item6 item[82];} State6;
typedef struct {u8 pad[0x420];u8 *asset;} Assets6;
extern State6 D_08B0FEF8;extern Assets6 sprite_resource_table;extern u8 D_00FFFFFF[];
extern void sprite_set_active_resource(s32),texture_bind_direct(void*,s32,s32);
extern void sprite_draw_x_advance_at(u16,u16,s16,s16,u16,u32);
extern void sprite_tile_set_pos_color(s16,s16,u16,u32),sprite_tile_draw_id(u16,s32,s32);
void battle_draw_particle_strip(void){s32 i,flip,width;State6*p;s16 x=0,t=0; s16 xx,yy;u32 color;
color=(((u32)(D_08B0FEF8.alpha*D_08B0FEF8.mult)/255)<<24)|(u32)D_00FFFFFF;
sprite_set_active_resource(66);texture_bind_direct(sprite_resource_table.asset+12,0,0);
sprite_set_active_resource(66);texture_bind_direct(sprite_resource_table.asset+12,0,0);
xx=0;yy=34;sprite_draw_x_advance_at(364,480,xx,yy,65535,color);
i=0;p=0;width=480;if(i<D_08B0FEF8.count){p=&D_08B0FEF8;do{t=p->item[0].x;if(!D_08B0FEF8.flip){x=t;flip=0;}else{x=width-t;flip=1;}
sprite_tile_set_pos_color(x,p->item[0].y,65535,color);sprite_tile_draw_id(376,flip,0);i++;p=(State6*)((u8*)p+8);
}while(i<D_08B0FEF8.count);}}