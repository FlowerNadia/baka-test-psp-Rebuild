s32 movie_allocation_span(s32 a,s32 b,s32 c){a=b;b=c>1?c:1;return a+b-1;}
extern f32 D_08957054,D_08957058;
s32 movie_classify_sync_delta(void*p,volatile f32 a,volatile f32 b){volatile f32 z=a-b;f32 d=z;s32 r;if(d>=D_08957054&&d<=D_08957058){r=*(s32*)((u8*)p+0x314);if(r!=2&&r!=4)r=d<0.0f?2:4;}else {r=1;if(d>=D_08957054)r=5;}return r;}