typedef struct Stream Stream;typedef struct{void*x[9];s32(*mode)(Stream*,s32);}VT;struct Stream{VT*vt;};
typedef struct{u8 pad[0x84];u8 ring[0x84];Stream*stream;}Movie;
extern s32 sceMpegRingbufferAvailableSize(void*),sceMpegRingbufferPut(void*,s32,s32);
extern void movie_report_error(char*,s32);
extern char D_08950CD0[],D_08950D04[],D_08950D58[],D_08950D9C[];
s32 movie_fill_mpeg_ring(Movie*p){
    s32 n,r=0;
    Stream*s=p->stream;
    void*ring=p->ring;
    n=sceMpegRingbufferAvailableSize(ring);
    s->vt->mode(s,1);
    if(n>0){
        r=sceMpegRingbufferPut(ring,32,n);
        if(r<0){
            switch(r){
            case (s32)0x80610103:movie_report_error(D_08950D04,r);break;
            case (s32)0x806101fe:movie_report_error(D_08950D9C,r);break;
            case (s32)0x80618007:movie_report_error(D_08950D58,r);break;
            default:movie_report_error(D_08950CD0,r);break;
            }
        }
    }
    return r;
}
