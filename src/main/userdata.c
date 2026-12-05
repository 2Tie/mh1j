#include "common.h"
#include "structs.h"
#include "main/option.h"
#include "main/userdata.h"

/* bss */
extern USER_DATA User_data0x3c6fc0;

/* data */
extern u32 h_rank_tbl0x351790[21];

/* extern */
extern u8 COM_R_No_10x38a874;
extern u8 network_work0x6b2a20[44]; // define struct
extern OPTION_WORK option_w0x3f20e0;
extern u8 Battle_type0x334ec0[124];

extern void all_reset0x162730(void);
extern void Net_all_reset0x26c090(s32);
extern void Lbc_set_prim0x5b7460(s32, s32, void*);
extern void Disp_back0x1637b0(void);
extern void fade_set0x10ef80(s32);
extern void cnWrap_BgmStop0x5b2620(void);
extern void McOperationSet0x2821d0(u8);
extern u8 McCardOperation0x2860d0(void);
extern u8 Fade_busy_ck0x10ed70(void);
extern void lbc_text_lobby_trans0x5b78f0(void*);
extern void memcpy0x19db70(void*, void*, u32);
extern u8 Get_weapon_id0x154530(WEAPON_EQP*);
extern f32 flAbs0x173540(f32);

s32 return_mc_save0x271ea0(void) {
    s32 result = false;

    switch (COM_R_No_10x38a874) {
        case 0: // init
            all_reset0x162730();
            Net_all_reset0x26c090(0);
            Lbc_set_prim0x5b7460(0, 0, Disp_back0x1637b0);
            fade_set0x10ef80(2);
            cnWrap_BgmStop0x5b2620();
            McOperationSet0x2821d0(8);
            COM_R_No_10x38a874 += 1;
            break;

        case 1: // mc op
            if (McCardOperation0x2860d0() != false) {
                COM_R_No_10x38a874 += 1;
                fade_set0x10ef80(1);
            }
            break;

        case 2: // fade
            if (Fade_busy_ck0x10ed70() != true) {
                COM_R_No_10x38a874 += 1;
            }
            break;

        case 3: // saved
            result = true;
            break;
    }

    lbc_text_lobby_trans0x5b78f0(&network_work0x6b2a20);

    return result;
}

void Load_userdata0x271fb0(u8 slot) {
    memcpy0x19db70(&User_data0x3c6fc0, &option_w0x3f20e0.saves[slot], sizeof(USER_DATA));
}

void Save_userdata0x271fe0(u8 slot) {
    memcpy0x19db70(&option_w0x3f20e0.saves[slot], &User_data0x3c6fc0, sizeof(USER_DATA));
}

void Set_equip_data0x272010(PLAYER_WORK* player, USER_DATA* user_data) {
    Set_equip_idx0x274120(user_data);

    player->gender = user_data->gender;
    player->face_type = user_data->face_type + 1;
    player->hair_type = user_data->hair_type;
    player->hair_color = user_data->hair_color;
    player->voice_type = user_data->voice_type;

    player->weapon_id = Get_weapon_id0x154530(&user_data->current_weapon);
    player->weapon = user_data->current_weapon;
    player->job = Battle_type0x334ec0[player->weapon_id];

    player->armor_leg = user_data->current_leg;
    player->armor_head = user_data->current_head;
    player->armor_body = user_data->current_body;
    player->armor_arm = user_data->current_arm;
    player->armor_waist = user_data->current_waist;
}

void Set_userdata0x2720e0(PLAYER_WORK* player) {
    USER_DATA* user_data = &User_data0x3c6fc0;
    s16 i;

    for (i = 0; i < 18; i++) {
        player->hunter_name[i] = user_data->hunter_name[i];
    }

    for (i = 0; i < 20; i++) {
        player->item_pouch[i].item = user_data->item_pouch[i].item;
        player->item_pouch[i].quantity = user_data->item_pouch[i].quantity;
    }

    player->voice_type = user_data->voice_type;
    player->weapon_id = Get_weapon_id0x154530(&user_data->current_weapon);
    player->weapon = user_data->current_weapon;

    Set_equip_data0x272010(player, user_data);
}

void ItemCopy_Pl2Ud0x272280(PLAYER_WORK* player) {
    memcpy0x19db70(User_data0x3c6fc0.item_pouch, &player->item_pouch, 20 * sizeof(ITEM_SLOT));
}

void ItemCopy_Ud2Pl0x2722a0(PLAYER_WORK* player) {
    memcpy0x19db70(&player->item_pouch, &User_data0x3c6fc0.item_pouch, 20 * sizeof(ITEM_SLOT));
}

void Gold_add0x2722c0(s32 value) {
    User_data0x3c6fc0.gold += value;
    if (User_data0x3c6fc0.gold > 9999999) {
        User_data0x3c6fc0.gold = 9999999;
    }
    if (User_data0x3c6fc0.gold < 0) {
        User_data0x3c6fc0.gold = 0;
    }
}

u8 Get_hunter_rank0x272320(USER_DATA* user_data) {
    u32* rank_tbl = h_rank_tbl0x351790;
    u8 rank = 0;

    while (*rank_tbl != 9999999) {
        if (user_data->hr_points < *rank_tbl) {
            return rank;
        }
        rank_tbl++;
        rank++;
    }

    return rank;
}

void Get_hunter_status0x272380(USER_DATA* user_data, u8* current_rank, u32* current_hrp, u32* hrp_next_rank) {
    u32* rank_tbl;

    *current_rank = 1;
    rank_tbl = &h_rank_tbl0x351790[1];
    *current_hrp = user_data->hr_points;

    while (*rank_tbl != 9999999) {
        if (user_data->hr_points < *rank_tbl) {
            break;
        }
        rank_tbl++;
        *current_rank += 1;
    }

    *hrp_next_rank = *rank_tbl;
}

void stop_level0x2723f0(USER_DATA* user_data, s32 rank) {
    user_data->hr_points = h_rank_tbl0x351790[rank - 1] - 1;
}

s32 Hunter_point_add_sub0x272410(USER_DATA* user_data, s32 value) {
    u8 rank = user_data->hunter_rank;
    u8 result = 0;

    if (value < 0 && user_data->hr_points < (u32) flAbs0x173540(value)) {
        user_data->hr_points = 0;
        result = 1;
    } else {
        user_data->hr_points += value;
    }

    if (user_data->hr_points > 9999999) {
        user_data->hr_points = 9999999;
    }

    if (user_data->hr_points < h_rank_tbl0x351790[rank - 1]) {
        user_data->hr_points = h_rank_tbl0x351790[rank - 1];
        user_data->hunter_rank = Get_hunter_rank0x272320(&User_data0x3c6fc0);
        return 1;
    }

    if (rank >= 20) {
        return 2;
    }

    while (true) {
        if (user_data->hr_points < h_rank_tbl0x351790[rank]) {
            user_data->hunter_rank = Get_hunter_rank0x272320(&User_data0x3c6fc0);
            return result;
        }

        switch (rank + 1) {
            case 5:
                if (Quest_clear_bit_ck0x273c80(39) == true) {
                    rank += 1;
                } else {
                    stop_level0x2723f0(user_data, 5);
                    result = 3;
                }
                break;

            case 9:
                if (Quest_clear_bit_ck0x273c80(9) == true) {
                    rank += 1;
                } else {
                    stop_level0x2723f0(user_data, 9);
                    result = 4;
                }
                break;

            case 13:
                if (Quest_clear_bit_ck0x273c80(101) == true) {
                    rank += 1;
                } else {
                    stop_level0x2723f0(user_data, 13);
                    result = 5;
                }
                break;

            case 17:
                if (Quest_clear_bit_ck0x273c80(79) == true) {
                    rank += 1;
                } else {
                    stop_level0x2723f0(user_data, 17);
                    result = 6;
                }
                break;

            case 19:
                if (Quest_clear_bit_ck0x273c80(97) == true) {
                    rank += 1;
                } else {
                    stop_level0x2723f0(user_data, 19);
                    result = 7;
                }
                break;

            case 20:
                if (Quest_clear_bit_ck0x273c80(107) == true) {
                    rank += 1;
                } else {
                    stop_level0x2723f0(user_data, 20);
                    result = 8;
                }
                break;

            default:
                rank += 1;
                break;
        }

        if (result != 0) {
            user_data->hunter_rank = Get_hunter_rank0x272320(&User_data0x3c6fc0);
            return result;
        }
    }
}

s32 Hunter_point_add0x272760(s32 value) {
    return Hunter_point_add_sub0x272410(&User_data0x3c6fc0, value);
}

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ud_item_stack0x272770);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ud_item_num_ck0x272a00);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ud_item_num_ck20x272a60);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ud_item_num_ck30x272b10);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ud_item_search_space0x272bf0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ud_item_erase0x272c40);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ud_stock_item_num_ck0x272ca0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ud_stock_item_num_ck30x272d00);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ud_u_item_stack0x272d60);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Event_flag_set0x272ec0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Event_flag_clear0x272f00);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Event_flag_ck0x272f50);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Omake_flag_set0x272f90);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Omake_flag_ck0x272fc0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Set_mini_data_to_pl0x272fe0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Get_pl_id0x2730a0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Copy_user_id0x273130);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Get_atk_value0x2731b0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Get_equip_value0x2733a0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Get_bowgun_atk0x273b50);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Quest_clear_bit_set0x273c20);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Quest_clear_bit_ck0x273c80);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Warehouse_search_space0x273cd0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Warehouse_equip_stack0x273d20);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Warehouse_equip_erase0x273d90);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Equip_idx_renew0x273e00);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Warehouse_equip0x273f50);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Warehouse_equip_out0x274010);

INCLUDE_ASM("asm/nonmatchings/main/userdata", equip_idx_ck0x2740b0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Set_equip_idx0x274120);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Now_equip_ck0x274330);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Warehouse_space_ck0x2743c0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Seisan_ok_ck0x2743e0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", gun_check0x274660);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Gun_level_up0x274690);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Get_Gun_level0x274710);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Gun_option_ck0x274760);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Gun_barrel_set0x2747c0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Gun_Silencer_set0x274850);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Gun_Scope_set0x2748e0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Equip_ok_ck0x274960);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Get_equip_bit0x274af0);

INCLUDE_ASM("asm/nonmatchings/main/userdata", wyvern_kill_cnt_up0x274c00);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Gunner_wasure_ck0x274c90);

INCLUDE_ASM("asm/nonmatchings/main/userdata", Ex_quest_ck0x274d60);
