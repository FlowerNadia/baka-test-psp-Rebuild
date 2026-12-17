extern void adxstmf_seek_and_read(void *);
void adxstmf_service_read_if_ready(s8 *a,s32 b){if(a[1]==2 && a[0x4d]==1 && a[0x49]==0) adxstmf_seek_and_read((void*)a);}