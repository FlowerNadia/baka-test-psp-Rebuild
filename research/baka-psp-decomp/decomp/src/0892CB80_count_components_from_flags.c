s32 jis_check_double_byte_code(u16 a){u32 x=a;u32 h=__builtin_allegrex_ext(x,8,7);u32 l=x&127;u32 top=x>>15;if((((u32)(h-33)>=94)|(l<33))||l>=127||(top!=0&&(((h==34)|(h==38))||h==39||(u32)(h-41)<3||(u32)(h-48)<62)))return 0;return 1;}
s32 count_components_from_flags(s32 a){s32 x,y;x=0;if(a&1)x=3;y=0;if(a&2)y=2;return (u32)(x+3)+y+((a&4)!=0);}
s32 count_total_components_from_flags(s32 a,s32 b){s32 x,y;x=0;if(b&1)x=3;y=0;if(b&2)y=2;return a*((u32)(x+3)+y+((b&4)!=0));}
typedef struct{float x,y,z;} Vec;
void vec3_subtract_into(Vec*a,Vec*b,Vec*c){Vec t;t.x=b->x-c->x;t.y=b->y-c->y;t.z=b->z-c->z;*a=t;}