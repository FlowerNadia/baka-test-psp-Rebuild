typedef struct IO IO;typedef struct {void*pad[9];s32(*check)(IO*,s32);}VT;struct IO{VT*vt;};
typedef struct {s32 pad;IO*io;s32 bits,avail,pos;char pad2[16];s32 pending;}BR;
extern void ahx_bitreader_refill(BR*);extern s32 ahx_bit_masks[];
s32 ahx_bitreader_has_bits(BR*p,s32 n){if(p->avail<n)ahx_bitreader_refill(p);{s32 r=0;if(p->avail>=n)r=1;return r;}}
s32 ahx_bitreader_read(BR*p,s32 n){s32 r;if(p->avail<n)ahx_bitreader_refill(p);r=0;if(p->avail<n){p->pos+=p->avail;p->avail=0;}else{s32 pos=p->pos,bits=p->bits,mask=ahx_bit_masks[n],remaining=p->avail-n;p->avail=remaining;r=(bits>>remaining)&mask;p->pos=pos+n;}return r;}
s32 ahx_bitreader_is_empty(BR*p){s32 r; s32 status=p->io->vt->check(p->io,1);r=0;if(status==0){r=1;if(p->avail!=0||p->pending!=0)r=0;}return r;}
typedef struct {char*base;char pad[0x1A0];s32 mode;char pad2[4];s32 count;void*reader;void*transform;char pad3[0x30];char work[0x3C];char a[0x200];char b[1];}Decoder;
extern void ahx_decode_subband_triplets(void*,void*,void*,void*,s32,void*,s32);
extern void ahx_synthesize_32(void*,void*,s32,void*);
s32 ahx_decode_pcm_block(Decoder*p,char*out){s32 r;void*w=p->work;void*a=p->a;void*b=p->b;s32 n=p->count;if(n==12)return 0;{ahx_decode_subband_triplets(p->reader,w,a,b,n>>2,p->base,p->mode);ahx_synthesize_32(p->transform,p->base,0,out);ahx_synthesize_32(p->transform,p->base+0x40,0,out+0x40);ahx_synthesize_32(p->transform,p->base+0x80,0,out+0x80);p->count++;r=0x60;}return r;}
