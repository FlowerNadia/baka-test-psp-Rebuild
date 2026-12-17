typedef struct Buffer {void*data;s32 size; s32 other[2];} Buffer;
typedef struct Stream Stream;
typedef struct Vtable {void* p[6]; void (*get)(Stream*,s32,s32,Buffer*); void(*put)(Stream*,s32,Buffer*);void(*release)(Stream*,s32,Buffer*);} Vtable;
struct Stream{Vtable *vt;};
typedef struct State {s8 active,mode,pad2,pad3,busy;u8 pad5[3];s32 count;u8 padC[16];Stream *input,*output;u8 pad24[0x2fc];s32 state;} State;
extern s32 aix_demux_route_packets(State*);
extern void aix_demux_read_header(State*);
extern void libc_copy_bytes(void*,void*,s32);
extern void sj_split_chunk(Buffer*,s32,Buffer*,Buffer*);
void aix_demux_service_step(State *a) {
 Buffer in, consumed, out;
 s8 active=a->active;
 if(active==1) {
  s8 mode=a->mode;
  if(mode==active) aix_demux_read_header(a);
  else if(mode==2 && a->busy==0) {
   s32 state=a->state;
   if(state==0) {if(aix_demux_route_packets(a)==-1) aix_demux_route_packets(a);}
   else if(state==active) {
    Stream *input=a->input;
    input->vt->get(input,1,0x7fffffff,&in);
    a->output->vt->get(a->output,0,in.size,&out);
    libc_copy_bytes(out.data,in.data,out.size);
    a->output->vt->release(a->output,1,&out);
    sj_split_chunk(&in,out.size,&in,&consumed);
    input->vt->release(input,0,&in);
    input->vt->put(input,1,&consumed);
    a->count+=out.size;
   }
  }
 }
}