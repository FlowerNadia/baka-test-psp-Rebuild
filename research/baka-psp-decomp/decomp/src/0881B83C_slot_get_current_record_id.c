typedef struct {u8 pad[12];u16 c,e;u8 p[22];u16 v26;u8 tail[88];} Rec128;
extern Rec128 D_0896AC30[];
typedef struct {u16 id;u8 pad[54];} Item56;
typedef struct {u8 pad[22];u16 count;Item56 *items;u16 (*data)[2];} Rec32;
extern Rec32 D_089722A0[];
u16 slot_record_image_id(s32 a,s32 b){s32 j=b&65535;s32 i=a&255;if(i!=1){if(i<7){Rec32*p=&D_089722A0[i];if(j<(s32)p->count)return p->items[j].id;return 65535;}return 65535;}return j;}
s32 slot_matches_current_ref_tag(s32 a,s32 b){s32 i=a&255;s32 j=b&65535;u16 k;Rec32*p;if(i!=1){k=D_0896AC30[i].c;if(k!=65535&&i<7){p=&D_089722A0[i];if(j<(s32)p->count){if(p->data[k][1]==p->data[j][1])return 1;}}return 0;}return 1;}
u16 slot_get_current_image_id(s32 a){return D_0896AC30[a&255].c;}
u16 slot_get_current_record_id(s32 a){return D_0896AC30[a&255].v26;}