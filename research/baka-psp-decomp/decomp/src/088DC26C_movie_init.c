typedef struct {s32 x[8];} ConfigDC;
extern s32 movie_init_refcount,movie_clock_server_id,movie_decode_server_id,movie_audio_priority_override,movie_audio_channel_override;
extern char D_089507E8[],D_08962CD0[],D_0895083C[],D_08950854[],D_08950868[];
extern char *D_08AE5FF4,*D_08AE6348;
extern ConfigDC movie_config;
extern s32 sceMpegInit(void);
extern void svm_init(void),adxt_init(void),movie_reader_init_stub(void);
extern void movie_clock_server(void),movie_decode_server(void);
extern s32 svm_register_named_server(s32,void(*)(void),s32,char*);
extern void movie_report_error(char*,...);
void movie_init(ConfigDC *p){
D_08AE6348=D_08962CD0;
if(movie_init_refcount==0){
movie_config=*p;
D_08AE5FF4=D_089507E8;
if(movie_config.x[1]<=0)movie_config.x[1]=1;
{ s32 err=sceMpegInit(); if(err)movie_report_error(D_08950868,err); }
svm_init();adxt_init();movie_reader_init_stub();
movie_clock_server_id=svm_register_named_server(2,movie_clock_server,0,D_0895083C);
movie_decode_server_id=svm_register_named_server(5,movie_decode_server,0,D_08950854);
movie_audio_channel_override=-1;movie_audio_priority_override=-1;
} movie_init_refcount++;
}