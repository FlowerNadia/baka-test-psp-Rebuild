extern float D_08956EA0;
float *gmo_unpack_rgba8(float *out, const u32 *in) {
u32 c=*in;
out[0]=(float)(c&255)*D_08956EA0;
out[1]=(float)((c>>8)&255)*D_08956EA0;
out[2]=(float)((c>>16)&255)*D_08956EA0;
out[3]=(float)((c>>24)&255)*D_08956EA0;
return out;
}