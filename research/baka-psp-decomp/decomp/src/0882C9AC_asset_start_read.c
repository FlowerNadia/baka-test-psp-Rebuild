typedef struct{char name[20];s32 offset;}Rec;
typedef struct{Rec*volatile records;s32 unk4;void*buffer;s16 id,offset,count;u8 state;}ReadState;
extern ReadState asset_file_state;
extern char disc_path_join_format[],disc_data_directory[],current_data_directory[];
extern s32 asset_bind_file(s32,char*,u8);extern void asset_release_binding(s32);
extern s32 asset_queue_path_read(s32,char*,void*,s32,s32),asset_queue_id_read(s32,void*,s32,s32),libc_format_bounded(char*,s32,char*,...);

s32 asset_start_read(s32 id, void *buffer, s32 count, s32 offset) {
    char path[64];
    s32 result = 0, fd, clamped, low;
    if (id < 10) {
        s32 sourceId = id;
        clamped = 2;
        if (sourceId <= 2) clamped = sourceId;
        id = clamped;
        clamped = (s32)&asset_file_state.records[sourceId];
        offset += ((Rec *)clamped)->offset;
        low = id < 3;
    } else {
        low = id < 3;
    }
    asset_file_state.id = id;
    asset_file_state.offset = offset;
    asset_file_state.count = count;
    asset_file_state.buffer = buffer;
    asset_file_state.state = 0;
    if (low) {
        result = asset_queue_id_read(id, buffer, count << 11, offset);
        goto done;
    } else if (id < 13) {
        count <<= 11;
        libc_format_bounded(path, 64, disc_path_join_format, current_data_directory, &asset_file_state.records[id]);
        if (asset_bind_file(3, path, 1) == 1)
            result = asset_queue_path_read(3, path, buffer, count, offset);
        goto done;
    } else {
        libc_format_bounded(path, 64, disc_path_join_format, disc_data_directory, &asset_file_state.records[id]);
        if (asset_file_state.records[id].offset == 0) {
            fd = asset_bind_file(3, path, 1);
            if (fd == 1) {
                if (!asset_queue_path_read(3, path, buffer, count, offset)) {
                    asset_release_binding(3);
                    return -1;
                }
                goto success;
            }
            if (fd == -1) return -1;
        }
    }
done:
    if (!result) goto failure;
success:
    return 1;
failure:
    return 0;
}