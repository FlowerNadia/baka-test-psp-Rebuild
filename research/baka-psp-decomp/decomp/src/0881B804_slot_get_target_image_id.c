typedef struct {u8 pad[12];u16 c,e;u8 p[22];u16 v26;u8 tail[88];} Rec128;
extern Rec128 D_0896AC30[];
typedef struct {s32 unk,base,unk8;u16 (*data)[2];s32 pad[4];} Rec32;
extern Rec32 D_089722A0[];
u16 slot_get_target_image_id(s32 a){return D_0896AC30[a&255].e;}
u16 slot_get_current_image_id(s32 a){return D_0896AC30[a&255].c;}
u16 slot_get_current_record_id(s32 a){return D_0896AC30[a&255].v26;}
u16 asset_group_sector_count(s32 a,s32 b){s32 i=a&255;b&=65535;if(i<7){Rec32 *p=&D_089722A0[i];return p->data[b+p->base][1];}return 0;}