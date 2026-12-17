typedef struct {u8 pad[8];u8 state,unused,a,b;u8 tail[116];} Channel128;
typedef struct {Channel128 channels[7];u8 pad[30];u16 counter;u8 pad2[17];u8 enabled;u8 tail[30];} AudioState;
typedef struct {u16 id;u8 active;u8 pad[29];} ChannelInfo;
extern AudioState D_0896AC30;
extern ChannelInfo D_089722A0[7];
extern void slot_reset_decode_state(void);
extern s32 slot_load_and_decode_step(s32,s32),slot_can_reuse_image(s32,s32,s32),slot_resolve_target_record(s32,s32);

s32 slot_prepare_image(u8 index, u16 id) {
    if (!D_0896AC30.enabled && D_089722A0[index].active) return 1;
    if (index >= 7) return 1;
    if (D_089722A0[index].id == 65535) return 1;
    if (id != 65535) {
        if ((index == 0 && (id & 2047) >= 84) ||
            (index == 2 && (id & 2047) >= 84) ||
            (index == 3 && (id & 2047) >= 84) ||
            (index == 4 && (id & 2047) >= 84) ||
            (index == 6 && (id & 2047) >= 84) ||
            (index == 1 && (id & 2047) >= 105)) {
            return 1;
        }
    }
    if (D_0896AC30.channels[index].state >= 2) return 1;
    id = slot_resolve_target_record(index, id);
    if (id != 65535 && D_089722A0[index].active) {
        if (slot_can_reuse_image(index, id, 0)) return 1;
        if (D_0896AC30.channels[index].state < 2) {
            if (!D_0896AC30.channels[index].state) {
                slot_reset_decode_state();
                D_0896AC30.channels[index].state = 1;
            }
            if (slot_can_reuse_image(index, id, 1) || slot_load_and_decode_step(index, id)) {
                D_0896AC30.channels[index].state = 2;
                D_0896AC30.channels[index].a = 0;
                D_0896AC30.channels[index].b = 0;
                D_0896AC30.counter = 0;
            }
        }
        return 0;
    }
    D_0896AC30.channels[index].state = 2;
    return 1;
}
