typedef struct {s32 pad;void*io;s32 bits; long avail; s32 pos;char pad2[16];s32 pending;}BR;
extern void ahx_bitreader_refill(BR*);extern s32 ahx_bit_masks[];
s32 ahx_bitreader_read(BR*p,s32 n){s32 r;if(p->avail<n)ahx_bitreader_refill(p);r=0;if(p->avail<n){p->pos+=p->avail;p->avail=0;}else{s32 pos=p->pos,bits=p->bits,mask=ahx_bit_masks[n],remaining=p->avail-n;p->avail=remaining;r=(bits>>remaining);p->pos=pos+n;r &= mask;}return r;}
