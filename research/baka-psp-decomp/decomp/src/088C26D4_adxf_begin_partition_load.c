typedef struct PtInfo {s32 zero,pad4,value8;u8 padC[2],flagE,flagF;char name[256];void*v110;s32 v114,v118;}PtInfo;
extern s32 D_08B23A94,D_08B23A98,D_08B23AA0,D_08AE5AEC;extern void*D_08B23AA4,*D_08AE5AE8;extern PtInfo*D_08B23570[256];
extern char D_0894DEFC[],D_0894DF28[],D_0894DF60[],D_0894DF8C[],D_0894DFB8[],D_0894DFE0[];
void adx_report_error(char*);void adxf_close_internal(void*);void *memset(void*,int,unsigned int);void crw_strncpy_ignoring_capacity(char*,s32,char*,s32);void*adxf_open_range_async_internal(char*,s32,s32,s32);void*adxf_open_afs_member_async_internal(s32,s32);s32 adxf_resolve_member_info(s32,s32,char*,s32*,s32*,s32*,s32*);

static s32 chkprmpt(u32 id, PtInfo *p)
{
    if (id >= 256) {
        adx_report_error(D_0894DF28);
        return -3;
    }
    if (p == 0) {
        adx_report_error(D_0894DF8C);
        return -3;
    }
    return 0;
}

static inline s32 is_null(u64 p){return (void*)(u32)p==0;}
static inline void copy_name(u64 s,u64 d,s32 cap,s32 n){crw_strncpy_ignoring_capacity((char*)(u32)d,cap,(char*)(u32)s,n);}
s32 adxf_begin_partition_load(u32 id,s32 a,s32 b,char*name,s32 offset,s32 amount,s32 extra,PtInfo*info,void*tmp,s32 size,s32 flag){
    struct {s32 offset,n,x,y;} out;
    s32 ret;
    out.offset=offset;
    if (D_08B23A98 == 2) {
        adx_report_error(D_0894DFE0);
        return -1;
    }
    if (D_08B23AA4) {
        adxf_close_internal(D_08B23AA4);
        D_08B23AA4 = 0;
    }
    D_08B23A94 = -1;
    D_08B23A98 = 1;
    if (is_null((u32)tmp)) {
        adx_report_error(D_0894DEFC);
        D_08B23A98 = 4;
        return -3;
    }
    if (size <= 0) {
        adx_report_error(D_0894DFB8);
        D_08B23A98 = 4;
        return -3;
    }
    ret = chkprmpt(id, info);
    if (ret != 0) {
        D_08B23A98 = 4;
        return ret;
    }
    D_08B23A98 = 2;
    D_08B23A94 = id;
    D_08B23AA0 = 0;
    memset(info, 0, 0x11C);
    D_08B23570[id] = info;
    info->zero = 0;
    if (name == NULL) {
        D_08B23AA4 = adxf_open_afs_member_async_internal(a, b);
        if (D_08B23AA4 == 0) {
            adx_report_error(D_0894DF60);
            D_08B23A98 = 4;
            return -1;
        }
        ret = adxf_resolve_member_info(a, b, info->name, &out.offset, &out.n, &out.x, &out.y);
        if (ret < 0) {
            D_08B23A98 = 4;
            return ret;
        }
        info->v114 = out.n;
    } else {
        copy_name((u32)name,(u32)info->name,256,256+((id<<1)%2));
        D_08B23AA4 = adxf_open_range_async_internal(info->name, out.offset, amount, extra);
        if (D_08B23AA4 == 0) {
            adx_report_error(D_0894DF60);
            D_08B23A98 = 4;
            return -1;
        }
        info->v114 = amount;
    }
    info->flagE = 0;
    info->flagF = flag;
    info->v110 = (void*)out.offset;
    D_08AE5AEC = size / 2048;
    D_08AE5AE8 = tmp;
    info->value8 = 0;
    return 0;
}