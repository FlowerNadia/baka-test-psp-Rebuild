typedef struct AmpNode{s32 value,time;} AmpNode;
typedef struct AmpChunk{AmpNode*data;s32 count,a,b;} AmpChunk;
typedef struct AmpStream AmpStream;
typedef struct AmpVtable{s32 pad[6];void(*get)(AmpStream*,s32,s32,AmpChunk*);void(*put)(AmpStream*,s32,AmpChunk*);void(*drop)(AmpStream*,s32,AmpChunk*);}AmpVtable;
struct AmpStream{AmpVtable*vtable;};
typedef struct {u8 pad[3];s8 channels;u8 p[124];AmpStream*streams[1];}Adxt;
extern char D_08949F90[];
extern void adx_report_error(char*),adx_lock_type_1(void),adx_unlock_type_1(void),adxt_query_time(Adxt*,s32*,s32*);
s32 adxt_GetAmplitude(Adxt*a,s32 channel){AmpChunk chunk;s32 time,other;AmpStream*s;s32 result;if(!a||a->channels<channel){adx_report_error(D_08949F90);return 0;}s=a->streams[channel];if(!s)return 0;adx_lock_type_1();adxt_query_time(a,&time,&other);for(;;){s->vtable->get(s,1,16,&chunk);if(!chunk.count){adx_unlock_type_1();return 0;}if(chunk.data->time<time){s->vtable->drop(s,0,&chunk);}else{result=chunk.data->value;s->vtable->put(s,1,&chunk);adx_unlock_type_1();return result;}}}