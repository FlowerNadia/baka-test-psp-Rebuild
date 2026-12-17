typedef struct Record{u32 hash; s32 size; s32 value;u8 data[32];}Record;
extern Record crifs_binder_records[16];
extern u32 crifs_hash_binder_name(void*,s32);
extern s32 libc_memcmp(void*,void*,s32);
Record*crifs_find_binder_record(void*data,s32 size){u32 i;Record*p=crifs_binder_records;u32 h=crifs_hash_binder_name(data,size);Record*q1,*q2,*q3;for(i=0;i<16;i+=4,p+=4){if(p[0].hash==h && p[0].size==size && libc_memcmp(p[0].data,data,size)==0)return p;q1=p+1;if(q1->hash==h && q1->size==size && libc_memcmp(q1->data,data,size)==0)return q1;q2=p+2;if(q2->hash==h && q2->size==size && libc_memcmp(q2->data,data,size)==0)return q2;q3=p+3;if(q3->hash==h && q3->size==size && libc_memcmp(q3->data,data,size)==0)return q3;}return 0;}