extern void adxf_enter(void),adxf_leave(void),adx_exec_server_group_5(void);
extern int adxf_begin_partition_load(int,int,int,int,int,int,int,int,void*,int,int);
extern int adxf_poll_partition_load_internal(int);
extern char D_08B23AC7[];
int adxf_load_partition_sync(int a,int b,int c){
int r,s,i,z,n; u32 p;
adxf_enter();p=(u32)D_08B23AC7;p &= ~31u;
r=adxf_begin_partition_load(a,0,0,b,0,0,0xfffff,c,(void*)p,0x800,0);
if(r>=0){for(;;){s=adxf_poll_partition_load_internal(a);z=0;if(s==3){break;}z=-1;if(s==4){break;}adx_exec_server_group_5();n=49999+((a<<1)&1);i=n+1;do{i-=25;}while(i!=0);}r=z;}
adxf_leave();return r;
}
