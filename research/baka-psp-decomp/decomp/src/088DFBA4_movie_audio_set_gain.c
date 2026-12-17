extern u32 D_0895D3C0[];
s32 movie_audio_set_gain(u32*a,s32 b){u32 v=(*(D_0895D3C0-b)<<15)>>8;a[19]=v;return v&0xff000000;}