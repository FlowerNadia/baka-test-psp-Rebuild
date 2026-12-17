static inline s32 penalty_fc(f32 x,s32 zero){s32 r;do {if(x>=100.0f){r=-80;break;}if(x<3.0f){r=-1;break;}r=zero-(s32)(x/3.0f);}while(0);return r;}
typedef struct ObjFC {s32 value;u8 rest[26];u8 id;} ObjFC;
typedef struct InfoFC {u8 rest[3];u8 a,b,c;} InfoFC;
extern u8 board_player_table[];
extern s32 board_players_find_by_rank(void*,s32),board_tile_count(void),board_tile_owner(s32),board_tile_price(s32),board_tile_fee(s32),board_tile_level_total(s32),board_player_sum_tile_prices(ObjFC*),board_player_sum_tile_levels(ObjFC*),board_cpu_use_landing_search(ObjFC*);
extern u32 board_tile_id(s32);
extern u8 board_tile_ownership_status(ObjFC*,s32);
extern s32 board_can_afford_buyout(s32,ObjFC*),board_cpu_score_property(ObjFC*,s32,s32);
extern InfoFC *board_get_turn_info(void);
extern ObjFC *items_get_or_default(void*,s32);
s32 board_cpu_score_landing(ObjFC *arg0, s32 arg1) {
    f32 temp_f12;
    s32 temp_17;
    s32 temp_17_2;
    s32 temp_17_3;
    s32 temp_20;
    s32 temp_21;
    s32 temp_22;
    s32 var_18;
    s32 var_22;
    s32 var_4;
    u32 temp_2;
    u8 temp_16;
    u8 temp_16_2;
    u8 temp_19;
    u8 temp_22_2;
    u8 temp_2_2;

    temp_17 = arg1 & 0xFF;
    var_18 = 0;
    temp_20 = board_players_find_by_rank(board_player_table, 0);
    if (temp_17 >= board_tile_count()) return 0;
{
        temp_21 = board_tile_owner(temp_17);
        temp_2 = board_tile_id(temp_17);
        switch (temp_2) {                           /* switch 1; irregular */
        case 0:                                     /* switch 1 */
        case 1:                                     /* switch 1 */
        case 2:                                     /* switch 1 */
        case 3:                                     /* switch 1 */
        case 4:                                     /* switch 1 */
        case 5:                                     /* switch 1 */
        case 7:                                     /* switch 1 */
        case 8:                                     /* switch 1 */
            var_18 = 0;
            break;
        case 6:                                     /* switch 1 */
            var_18 = -0xC;
            break;
        case 9:                                     /* switch 1 */
            var_18 = -0xA;
            break;
        default:                                    /* switch 1 */
            temp_2_2 = board_tile_ownership_status(arg0, temp_17);
            if(temp_2_2==0){
                temp_22 = board_tile_fee(temp_17);
                var_4 = arg0->value + board_player_sum_tile_prices(arg0);
                if (var_4 <= 0) {
                    var_4 = 1;
                }
                temp_f12 = ((f32) temp_22 / (f32) var_4) * 100.0f;
                var_22=penalty_fc(temp_f12,var_18);
                var_18 = var_22;
                if (board_can_afford_buyout(temp_17, arg0) != 0) {
                    var_18 = var_22 + board_cpu_score_property(arg0, temp_17, 1);
                    temp_17_2 = board_tile_level_total(temp_17);
                    temp_22_2 = board_get_turn_info()->b;
                    if (temp_17_2 >= (temp_22_2 - board_player_sum_tile_levels(arg0))) {var_18+=0x50;}else {
                        if (temp_20 != arg0->id) {
                            temp_16 = board_get_turn_info()->b;
                            if ((temp_16 - board_player_sum_tile_levels(items_get_or_default(board_player_table, temp_21))) < 6) {
                                var_18 += 0xA;
                            }
                        }
                    }
                }
                }else if(temp_2_2==1){
                if (board_tile_price(temp_17) < arg0->value) {
                    var_18 = board_cpu_score_property(arg0, temp_17, 0);
                    temp_17_3 = board_tile_level_total(temp_17);
                    temp_19 = board_get_turn_info()->b;
                    if (temp_17_3 >= (temp_19 - board_player_sum_tile_levels(arg0))) {
                        var_18 += 0x50;
                    } else if (board_cpu_use_landing_search(arg0) != 0) {
                        var_18 += 8;
                    }
                }
                }else if(temp_2_2==2){
                temp_16_2 = board_get_turn_info()->c;
                if ((temp_16_2 - board_get_turn_info()->a) < 6) {
                    var_18 = -8;
                }
            }
            break;
        }
        return var_18;
    }
    return 0;
}
