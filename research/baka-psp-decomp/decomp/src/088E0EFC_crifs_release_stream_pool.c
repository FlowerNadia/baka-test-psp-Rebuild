typedef struct{s8 active;char rest[39];} Entry;
extern Entry crifs_stream_pool[40];extern u8 crifs_base_path[256];extern volatile s32 crifs_stream_pool_refcount;
extern void crifs_close(Entry*);extern void cri_zero_memory(void*,s32);
void crifs_release_stream_pool(void){
 crifs_stream_pool_refcount--;
 if(crifs_stream_pool_refcount==0){
 s32 i=0;Entry*p=crifs_stream_pool;
 do{
 if(p[0].active)crifs_close(p);
 Entry*q1=p+1;if(q1->active)crifs_close(q1);
 Entry*q2=p+2;if(q2->active)crifs_close(q2);
 Entry*q3=p+3;if(q3->active)crifs_close(q3);
 Entry*q4=p+4;s32 again;
 if(q4->active){i+=5;crifs_close(q4);again=i<40;}else{i+=5;again=i<40;}
 p+=5;if(!again)break;
 }while(1);
 cri_zero_memory(crifs_base_path,256);cri_zero_memory(crifs_stream_pool,1600);
 }
}