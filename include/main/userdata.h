#ifndef USERDATA_H
#define USERDATA_H

#include "types.h"

s32 return_mc_save0x271ea0(void);
void Load_userdata0x271fb0(u8 slot);
void Save_userdata0x271fe0(u8 slot);
void Set_equip_data0x272010(PLAYER_WORK* player, USER_DATA* user_data);
void Set_userdata0x2720e0(PLAYER_WORK* player);
void ItemCopy_Pl2Ud0x272280(PLAYER_WORK* player);
void ItemCopy_Ud2Pl0x2722a0(PLAYER_WORK* player);
void Gold_add0x2722c0(s32 value);
u8 Get_hunter_rank0x272320(USER_DATA* user_data);
void Get_hunter_status0x272380(USER_DATA* user_data, u8* current_rank, u32* current_hrp, u32* hrp_next_rank);
void stop_level0x2723f0(USER_DATA* user_data, s32 rank);
s32 Hunter_point_add_sub0x272410(USER_DATA* user_data, s32 value);
s32 Hunter_point_add0x272760(s32 value);
u16 Ud_item_stack0x272770(u16 item, s16 quantity);
s16 Ud_item_num_ck0x272a00(u16 item);
s16 Ud_item_num_ck20x272a60(u16 item);
s16 Ud_item_num_ck30x272b10(u16 item);
s32 Ud_item_search_space0x272bf0(void);
s32 Ud_item_erase0x272c40(s16 item_index);
s16 Ud_stock_item_num_ck0x272ca0(u16 item);
s16 Ud_stock_item_num_ck30x272d00(u16 item);
u16 Ud_u_item_stack0x272d60(u16 item, u16 quantity);
void Event_flag_set0x272ec0(s32 flag_id);
void Event_flag_clear0x272f00(s32 flag_id);
s32 Event_flag_ck0x272f50(s32 flag_id);
void Omake_flag_set0x272f90(s32 flag_id);
s32 Omake_flag_ck0x272fc0(s32 flag_id);
// Set_mini_data_to_pl0x272fe0
// Get_pl_id0x2730a0
// Copy_user_id0x273130
// Get_atk_value0x2731b0
// Get_equip_value0x2733a0
// Get_bowgun_atk0x273b50
// Quest_clear_bit_set0x273c20
s32 Quest_clear_bit_ck0x273c80(s32);
// Warehouse_search_space0x273cd0
// Warehouse_equip_stack0x273d20
// Warehouse_equip_erase0x273d90
// Equip_idx_renew0x273e00
// Warehouse_equip0x273f50
// Warehouse_equip_out0x274010
// equip_idx_ck0x2740b0
void Set_equip_idx0x274120(USER_DATA*);
// Now_equip_ck0x274330
// Warehouse_space_ck0x2743c0
// Seisan_ok_ck0x2743e0
// gun_check0x274660
// Gun_level_up0x274690
// Get_Gun_level0x274710
// Gun_option_ck0x274760
// Gun_barrel_set0x2747c0
// Gun_Silencer_set0x274850
// Gun_Scope_set0x2748e0
// Equip_ok_ck0x274960
// Get_equip_bit0x274af0
// wyvern_kill_cnt_up0x274c00
// Gunner_wasure_ck0x274c90
// Ex_quest_ck0x274d60

#endif