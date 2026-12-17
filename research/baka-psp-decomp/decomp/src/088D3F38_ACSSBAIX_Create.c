void aixp_set_track_volume(s32,s32,s32);
void acssbaix_set_track_volume(s32 *a,s32 b,s32 c){aixp_set_track_volume(a[1],b,c < -960 ? -960:c);}
extern u8 acssbaix_method_table[]; extern char D_0894FBB4[],D_0894FBE8[];
void acs_report_error(char *);
void *ACSSBAIX_Create(u32 *a,u32 size){char *err; if(!a){acs_report_error(D_0894FBB4);return 0;}else if(size<16){acs_report_error(D_0894FBE8);return 0;}else {a[0]=(u32)acssbaix_method_table;a[1]=0;a[2]=0;a[3]=0;return a;}return 0;}
typedef struct {s8 mode;u8 pad[3];s32 sign;u8 pad2[28];s32 x,y;} Obj;
void acsfdr_reverse_fade(Obj *a){s32 t=a->x;a->x=a->y;a->y=t;a->sign=-a->sign;if(a->mode==3)a->mode=2;}
s32 acsfdr_volume_to_position(void);
void acsfdr_set_volume(s32 *a,s32 b){a[7]=b;a[8]=acsfdr_volume_to_position();}
