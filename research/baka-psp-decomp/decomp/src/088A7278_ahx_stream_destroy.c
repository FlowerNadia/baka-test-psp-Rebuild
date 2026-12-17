extern s32 ahx_stream_refcount;
extern char D_0894A8AC[],*D_08ADAD24;
extern void ahx_get_default_allocation_table(s32*,s32*),ahx_get_default_scale_table(s32*,s32*),ahx_get_default_synthesis_matrix(s32*,s32*),ahx_get_synthesis_table_span(s32*,s32*);
extern void ahx_set_allocation_table(s32,s32),ahx_set_scale_table(s32,s32),ahx_set_synthesis_matrix(s32,s32),ahx_set_synthesis_window(s32,s32),ahx_decoder_init(void);
void ahx_stream_init(void){s32 v[4];D_08ADAD24=D_0894A8AC;if(!ahx_stream_refcount){ahx_get_default_allocation_table(v,v+1);ahx_set_allocation_table(v[0],v[1]);ahx_get_default_scale_table(v,v+1);ahx_set_scale_table(v[0],v[1]);ahx_get_default_synthesis_matrix(v,v+1);ahx_set_synthesis_matrix(v[0],v[1]);ahx_get_synthesis_table_span(v,v+1);ahx_set_synthesis_window(v[0],v[1]);ahx_decoder_init();}ahx_stream_refcount++;}
extern void ahx_bitreader_clear(s32),ahx_decoder_destroy(s32);
extern void memset(void*,s32,s32);
void ahx_stream_destroy(s32 *p){s32 t;if(p){t=p[1];if(t){p[1]=0;ahx_bitreader_clear(t);}t=p[0];if(t){p[0]=0;ahx_decoder_destroy(t);}memset(p,0,0x5c);}}
void ahx_stream_set_output(s32 *p,s32 i,s32 v){*(s32*)((char*)p+i*4+0x14)=v;}
extern void ahx_bitreader_bind(s32,s32),ahx_decoder_bind_reader(s32,s32);
void ahx_stream_start(s32 *p){p[13]=0x7fffffff;p[15]=-1;p[3]=0;p[7]=0;p[8]=0;p[9]=0;p[10]=0;p[11]=0;p[12]=0;p[16]=0;p[17]=0;ahx_bitreader_bind(p[1],p[4]);ahx_decoder_bind_reader(p[0],p[1]);((s8*)p)[9]=1;}