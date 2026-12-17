extern void *memset(void *, int, unsigned);
extern void ahx_synthesis_clear(void *);
extern void *ahx_synthesis_create(void *, int);
void ahx_decoder_reset(unsigned char *p) {
void *old = *(void **)(p+0x1b4);
*(int *)(p+0x1b8)=0;
*(int *)(p+0x1bc)=0;
*(int *)(p+0x1c0)=0;
*(int *)(p+0x1c4)=0;
*(int *)(p+0x1c8)=0;
*(int *)(p+0x1cc)=0;
*(int *)(p+0x1d0)=0;
*(int *)(p+0x1d4)=0;
*(int *)(p+0x1d8)=0;
*(int *)(p+0x1dc)=0;
*(int *)(p+0x1e0)=0;
*(int *)(p+0x1e4)=0;
memset(p+0x1e8,0,0x3c);
memset(p+0x224,0,0x100);
memset(p+0x324,0,0x100);
memset(p+0x424,0,0x300);
memset(*(void **)p,0,0x180);
memset(p+0x724,0,0x300);
p[0x1a9]=0;
*(int *)(p+0x1ac)=0;
if (*(void **)(p+0x1b4)) {
void *v=*(void **)(p+0x1b4);
*(void **)(p+0x1b4)=0;
ahx_synthesis_clear(v);
*(void **)(p+0x1b4)=ahx_synthesis_create(old,0x81c);
}
}