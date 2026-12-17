static inline s16 read16(u8 **p){s16 x=((*p)[0]<<8)|(*p)[1]; *p+=2; return x;}
static inline s8 read8(u8 **p){return *(*p)++;}
void adx_read_loop_count(u8*p,void*q){p+=2;*(s16*)((u8*)q+14)=read16(&p);}
void adx_read_channel_extension(u8*p,void*q){s16 a; s8 b; a=read16(&p);*(s16*)q=a;if(a>0)*(s16*)((u8*)q+2)=read16(&p);else p+=2;
b=read8(&p);((s8*)q)[4]=b;if(b>0)((u8*)q)[5]=read8(&p);else p++;
b=read8(&p);((s8*)q)[6]=b;if(b>0)((u8*)q)[7]=read8(&p);else p++;
b=read8(&p);((s8*)q)[8]=b;if(b>0)((u8*)q)[9]=read8(&p);else p++;
b=read8(&p);((s8*)q)[10]=b;if(b>0)((u8*)q)[11]=read8(&p);
}
extern s32 adx_stereo_decoder_selector;
extern void adx_decode_keyed_stereo_to_dual_mono(s32,s32,void*,void*,s32,s32,s16,s16,s32,s16,s16);
extern void adx_decode_keyed_stereo_blocks(s32,s32,void*,void*,s32,s32,s16,s16,s32,s16,s16);
void adx_dispatch_stereo_decode(s32 a,s32 b,void*c,void*d,s32 e,s32 f,s16 g,s16 h,s32 i,s16 j,s16 k){if(adx_stereo_decoder_selector==0)adx_decode_keyed_stereo_blocks(a,b,c,d,e,f,g,h,i,j,k);else adx_decode_keyed_stereo_to_dual_mono(a,b,c,d,e,f,g,h,i,j,k);}
extern void au_output_pcm16_be(void*),process_u8_pcm_output(void*),process_table_u8_pcm_output(void*);
void au_dispatch_pcm_output(void*p){s32 v=*(s16*)((u8*)p+0x9c);if(v==2)process_table_u8_pcm_output(p);else if(v==1)process_u8_pcm_output(p);else au_output_pcm16_be(p);}
