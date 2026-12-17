typedef struct {u8 p[0x10];s32 size0;u8 q[0x1c];s32 size1;u8 r[0xc];s32 size2;u32 z;u32 hash[3];} H8420;
s32 cpk_packet_needs_xor(void*);void cpk_xor_table(u8*,s32);extern s32 cpk_checksum_enabled;
s32 cpk_verify_table_packet(H8420 *h,u32 kind,u8 *data) {
 u8 *p=data+16; u32 hash; s32 size;u32 expected;
 switch(kind) {
 case 0:size=h->size0;expected=h->hash[0];hash=0xdeadbeef;break;
 case 1:size=h->size1;expected=h->hash[1];hash=0xbeefdead;break;
 case 2:size=h->size2;expected=h->hash[2];hash=0xbeef00;break;
 default:return 0;
 }
 if(expected) {
 {s32 crypt=cpk_packet_needs_xor(data);size-=16;if(crypt) cpk_xor_table(p,size);}
 if(cpk_checksum_enabled) {
size--; if(size != -1) {
s32 stop=-1; s32 rem=(~size)&3;
if(!rem) goto loop4; {if(rem>=3) goto one; if(rem<2) {hash=hash*769+*p++;size--;} hash=hash*769+*p++;size--;one:hash=hash*769+*p++;size--;}
if(size != stop) {u8 *q; loop4:q=p; do {hash=hash*769+q[0];hash=hash*769+q[1];hash=hash*769+q[2];hash=hash*769+q[3];size-=4;q+=4;}while(size != stop);}
}
 hash=hash ? ~hash : -2;
 if(expected!=hash) return -1;
 }
 } else if(size) return -1;
 return 0;
}