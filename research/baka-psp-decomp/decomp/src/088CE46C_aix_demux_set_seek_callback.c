void adxb_set_progress_callback(s32*p,s32 a,s32 b){p[59]=a;p[60]=b;}
void adxb_set_key_words(s16*p,s32 a,s32 b,s32 c){p[80]=a;p[81]=b;p[82]=c;}
void aix_demux_set_header_callback(s32*p,s32 a,s32 b){p[201]=a;p[202]=b;}
void aix_demux_set_seek_callback(s32*p,s32 a,s32 b){p[203]=a;p[204]=b;}