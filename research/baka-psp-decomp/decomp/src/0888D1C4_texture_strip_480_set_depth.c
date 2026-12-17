extern s32 gallery_thumbnail_pack_offsets[2];
typedef struct {s32 a[3];s32 fieldC;s16 x,y,z,w;} State;
typedef struct {s32 a[3];s32 fieldC;s32 b[4];s32 field20;s32 c[3];} Entry;
typedef struct {u8 p[7];u8 index;u8 q[20];} Selector;
extern State texture_strip_480_state;extern Entry asset_group4_descriptors[6];extern Selector asset_load_state;
void render_set_vertex_depth(u16,void*);void draw_textured_strip_480(void*,void*);
s32 gallery_thumbnail_pack_get_offset(u16 a){if(a<2)return gallery_thumbnail_pack_offsets[a];else return 0;}
void texture_strip_480_set_depth(u16 a){texture_strip_480_state.z=a;render_set_vertex_depth(a,&texture_strip_480_state);}
void texture_draw_strip_480_tinted(s32 a){texture_strip_480_state.fieldC=a;draw_textured_strip_480(&texture_strip_480_state.a[2],&texture_strip_480_state);texture_strip_480_state.x=0;texture_strip_480_state.y=0;}
void texture_set_selected_group4_offsets(s32 a,s32 b){Entry*p=&asset_group4_descriptors[asset_load_state.index];p->fieldC=a;p->field20=b;}