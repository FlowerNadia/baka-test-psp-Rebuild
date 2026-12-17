/* identical to ahx_stream_get_pcm_bits (matched), with its names changed by decompdecomp */
extern void ahx_get_optional_pair_20b_20d(s32);
void ahx_get_header_byte_pair(s32 *p) { ahx_get_optional_pair_20b_20d(*p); }
typedef struct {s32 addr; s32 size;} Slice;
void ahx_stream_split_pcm_chunk(Slice *a,s32 n,Slice *b,Slice *c) {
s32 t,v,r; b->addr=a->addr; t=a->size; b->size=t; c->size=t;
v=b->size; if(n<v){b->size=n;v=n;} r=c->size-v;c->size=r;
if(r==0){c->addr=0;return;} c->addr=b->addr+b->size;
}
extern s32 ahx_stream_refcount;
extern char D_0894A8AC[];
extern char *D_08ADAD24;
extern void ahx_get_default_allocation_table(s32*,s32*),ahx_get_default_scale_table(s32*,s32*),ahx_get_default_synthesis_matrix(s32*,s32*),ahx_get_synthesis_table_span(s32*,s32*);
extern void ahx_set_allocation_table(s32,s32),ahx_set_scale_table(s32,s32),ahx_set_synthesis_matrix(s32,s32),ahx_set_synthesis_window(s32,s32),ahx_decoder_init(void),ahx_decoder_finish(void);
void ahx_stream_init(void) {
s32 a,b;
D_08ADAD24=D_0894A8AC;
if(ahx_stream_refcount==0){
ahx_get_default_allocation_table(&a,&b);ahx_set_allocation_table(a,b);
ahx_get_default_scale_table(&a,&b);ahx_set_scale_table(a,b);
ahx_get_default_synthesis_matrix(&a,&b);ahx_set_synthesis_matrix(a,b);
ahx_get_synthesis_table_span(&a,&b);ahx_set_synthesis_window(a,b);
ahx_decoder_init();
} ahx_stream_refcount++;
}
void ahx_stream_finish(void){if(ahx_stream_refcount==1)ahx_decoder_finish();ahx_stream_refcount--;}
