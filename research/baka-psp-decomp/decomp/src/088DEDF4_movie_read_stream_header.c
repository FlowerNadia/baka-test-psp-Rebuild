typedef struct Stream Stream;
typedef struct VTable { void *pad[6]; void (*read)(Stream*,s32,s32,void*); void (*cancel)(Stream*,s32,void*); void (*consume)(Stream*,s32,void*); s32 (*count)(Stream*,s32); } VTable;
struct Stream {VTable *vt;};
typedef struct Movie {u8 p0[0x108]; Stream *stream; u8 p10c[0xa4]; s32 arg; u8 p1b4[0x10c]; u32 size; u32 offset; u8 p2c8[0x58]; s32 state;} Movie;
extern void movie_reader_get_status(s32);
extern void movie_report_error(char*,s32);
extern s32 sceMpegQueryStreamOffset(void*,void*,u32*);
extern s32 sceMpegQueryStreamSize(void*,u32*);
extern char D_08951228[],D_08951260[];
static __inline__ s32 fail_movie(Movie*m,void*pair,char*message,s32 err){movie_report_error(message,err);m->stream->vt->cancel(m->stream,1,pair);return 7;}
s32 movie_read_stream_header(Movie *m) {
 struct {void *data; u32 size; u32 reserved[2];} pair; u32 offset; s32 err; char *message;
 if(m->state==1) return 2;
 movie_reader_get_status(m->arg);
 if(m->stream->vt->count(m->stream,1)<0x800) return 1;
 m->stream->vt->read(m->stream,1,0x800,&pair);
 err=sceMpegQueryStreamOffset((u8*)m+0x80,pair.data,&offset);
 if(__builtin_expect(err!=0,0))return fail_movie(m,&pair,D_08951228,err);{
 err=sceMpegQueryStreamSize(pair.data,&m->size);
 if(__builtin_expect(err!=0,0))return fail_movie(m,&pair,D_08951260,0);
 m->stream->vt->consume(m->stream,0,&pair);m->offset=offset;return 2;
 }
}