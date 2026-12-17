s32 pspci_compare_path_byte(s32 a,s32 b){s32 x=(s8)a,y=(s8)b;if(y==92)y=47;if(x==92)x=47;return x==y?0:-1;}
extern void pspm_resampler_set_input_rate(s32,s32);
void pspm_set_sample_rate(void*a,s32 b){s32*p,i;if(a){i=0;if(*((s8*)a+2)>0){p=(s32*)((u8*)a+4);do{i++;pspm_resampler_set_input_rate(*p,b);p++;}while(i<*((s8*)a+2));}*(s32*)((u8*)a+0x34)=b;}}
extern void pspmmix_add_pcm16(s32,s32,s32),pspmmix_add_shifted_pcm16(s32,s32,s32,s32),pspmmix_add_scaled_pcm16(s32,s32,s32,s32);
void pspmmix_apply_block_gain(s32 a,s32 b,s32 c){switch(c){case 255:pspmmix_add_pcm16(a,b,16);break;case 0:break;case 128:pspmmix_add_shifted_pcm16(a,b,1,16);break;case 64:pspmmix_add_shifted_pcm16(a,b,2,16);break;default:pspmmix_add_scaled_pcm16(a,b,c,16);break;}}
extern void pspmmix_mix_output_block(void*);
void pspmmix_update(void*p){if(p&&*((s8*)p+1)==1)pspmmix_mix_output_block(p);}
