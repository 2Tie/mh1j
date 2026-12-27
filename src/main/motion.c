#include "common.h"
#include "structs.h"
#include "main/motion.h"

extern AAN* aan_ofs_calc0x125730(AAN_CTR*, s32);
extern s32 aan_ctr_get0x1257d0(AAN_CTR*, s32);

extern s32* flCreateMotionSetHandle0x173b00(MOTION_SET*);
extern void flGetFrame0x16f790(FMS_FRAME*);
extern void flReleaseFrame0x16f7b0(FMS_FRAME*);
extern s32 plCreateMotionSetFromAAN0x18f370(MOTION_SET* set, u8* base, AAN* aan);
extern u8 Em_max_parts_get0x10b770(s32);

extern void cpApplyMatrix0x120370(MATRIX, s32, f32*);
extern void cpRotMatrix0x1202c0(s32[], MATRIX);
extern void flmatMakeScale0x171d50(MATRIX, f32, f32, f32);
extern void flmatMul0x172a30(MATRIX, MATRIX, MATRIX);
extern s32 pl_flag_ck0x14ef60(PLAYER_WORK*, u32);

//bss
extern s32 com_mot_han_ofs0x3ccf70[];
extern s32 pl_mot_han_ofs0x3cce70[];
extern s32 em_mot_han_ofs0x3ccdf0[];
extern u8* data_load_ptr0x38a240;
extern s32* motion_set_handle_tbl0x3c8de0[]; //4100 big
extern void* pl_area_top0x38a224;

void create_plcom_motion0x125340(void) {
    FMS_FRAME mem_frame;
    MOTION_SET mot;
    AAN_CTR* aan_bin;
    s32 base;
    s32 ctr_count;
    s32 cur_container;
    s32 cur_aan;
    s32 aan_counter;
    void* work_ptr;
    s32* com_mot_handles;
    s32** mot_handles;

    mot_handles = motion_set_handle_tbl0x3c8de0;
    aan_bin = pl_area_top0x38a224;
    aan_counter = 0;
    
    for(cur_container = 0; cur_container < 10; cur_container++) {
        com_mot_handles = com_mot_han_ofs0x3ccf70;
        com_mot_handles[cur_container] = aan_counter;
        ctr_count = aan_ctr_get0x1257d0(aan_bin, cur_container);

        base = cur_container*AAN_CONTAINER_MAX;
        for(cur_aan = 0; cur_aan < ctr_count; cur_aan++,aan_counter++) {
            work_ptr = aan_ofs_calc0x125730(aan_bin, cur_aan + base);
            if (work_ptr != NULL) {
                flGetFrame0x16f790(&mem_frame);
                plCreateMotionSetFromAAN0x18f370(&mot, data_load_ptr0x38a240, work_ptr);
                work_ptr = flCreateMotionSetHandle0x173b00(&mot);
                flReleaseFrame0x16f7b0(&mem_frame);
                mot_handles[aan_counter] = work_ptr;
            } else {
                mot_handles[aan_counter] = NULL;
            }
        }
    }
}

void create_pl_motion0x125470(s32 player) {
    FMS_FRAME mem_frame;
    MOTION_SET mot;
    AAN_CTR* aan_bin;
    s32 base;
    s32 ctr_count;
    s32 cur_container;
    s32 cur_aan;
    s32 aan_counter;
    void* work_ptr;
    s32* pl_mot_handles;
    s32** mot_handles;

    mot_handles = &motion_set_handle_tbl0x3c8de0[player * MOTION_SET_PLAYER_COUNT + MOTION_SET_PLAYER_OFFSET];
    aan_bin = pl_area_top0x38a224;
    aan_counter = 0;
    
    for(cur_container = 0; cur_container < 6; cur_container += 1) {
        pl_mot_handles = &pl_mot_han_ofs0x3cce70[player*8];
        pl_mot_handles[cur_container] = aan_counter;
        ctr_count = aan_ctr_get0x1257d0(aan_bin, cur_container);

        base = cur_container*AAN_CONTAINER_MAX;
        for (cur_aan = 0; cur_aan < ctr_count; cur_aan ++, aan_counter += 1) {
            work_ptr = aan_ofs_calc0x125730(aan_bin, cur_aan + base);
            if (work_ptr != NULL) {
                flGetFrame0x16f790(&mem_frame);
                plCreateMotionSetFromAAN0x18f370(&mot, data_load_ptr0x38a240, work_ptr);
                work_ptr = flCreateMotionSetHandle0x173b00(&mot);
                flReleaseFrame0x16f7b0(&mem_frame);
                mot_handles[aan_counter] = work_ptr;
            } else {
                mot_handles[aan_counter] = NULL;
            }
        }
    }
}

void create_em_motion0x1255c0(s32 slot, s16 species) {
    FMS_FRAME mem_frame;
    MOTION_SET mot;
    AAN_CTR* aan_bin;
    u8 em_parts;
    s32 base;
    s32 ctr_count;
    s32 cur_container;
    s32 cur_aan;
    s32 aan_counter;
    void* work_ptr;
    s32** mot_handles;
    s32* em_mot_handles;

    mot_handles = &motion_set_handle_tbl0x3c8de0[slot * MOTION_SET_MONSTER_COUNT + MOTION_SET_MONSTER_OFFSET];
    aan_bin = pl_area_top0x38a224;
    
    em_parts = Em_max_parts_get0x10b770(species);
    aan_counter = 0;

    for(cur_container = 0; cur_container < em_parts*2; cur_container++) {
        em_mot_handles = &em_mot_han_ofs0x3ccdf0[slot * 8];
        em_mot_handles[cur_container] = aan_counter;
        ctr_count = aan_ctr_get0x1257d0(aan_bin, cur_container);

        base = cur_container * AAN_CONTAINER_MAX;
        for (cur_aan = 0;cur_aan < ctr_count; cur_aan += 1, aan_counter += 1) {
            work_ptr = aan_ofs_calc0x125730(aan_bin, cur_aan + base);
            if (work_ptr != 0) {
                flGetFrame0x16f790(&mem_frame);
                plCreateMotionSetFromAAN0x18f370(&mot, data_load_ptr0x38a240, work_ptr);
                work_ptr = flCreateMotionSetHandle0x173b00(&mot);
                flReleaseFrame0x16f7b0(&mem_frame);
                mot_handles[aan_counter] = work_ptr;
            } else {
                mot_handles[aan_counter] = 0;
            }
        }
    }
}

AAN* aan_ofs_calc0x125730(AAN_CTR* data, s32 animidx) {
    AAN_CTR* target_ctr;
    s32 target_anim;
    s32 aan_off;
    u8* out;

    
    out = (u8*)data;
    target_ctr = data + animidx / AAN_CONTAINER_MAX; //the container pointer, top bit for secondary
    target_anim = animidx % AAN_CONTAINER_MAX;
    if (target_anim >= target_ctr->count) { //animation in result?
        return NULL;
    }
    //data head, plus offset gets to table, plus index is pointer to animpair?
    data = (AAN_CTR*)(((AAN**)data + (s32)target_ctr->aan_table / 4));
    aan_off = (s32)((AAN**)data)[target_anim];
    if (aan_off == -1) {
        return NULL;
    }

    out += aan_off;
    return (AAN*)out;
}

s32 aan_ctr_get0x1257d0(AAN_CTR* ctr, s32 which) {
    return (ctr + which)->count;
}

INCLUDE_ASM("asm/nonmatchings/main/motion", calc_ofs_velocity0x1257e0);

void calc_velocity0x125820(f32 result[], f32 vec1[], f32 scale1, f32 vec2[], f32 scale2) {
    result[0] = vec1[0] * scale1 + vec2[0] * scale2;
    result[1] = vec1[1] * scale1 + vec2[1] * scale2;
    result[2] = vec1[2] * scale1 + vec2[2] * scale2;
}

void pl_velocity_sub0x125860(PLAYER_WORK* player, s32 distance) {
    f32 offset_vec[3];
    MATRIX offset_mat;
    MATRIX scale_mat;

    cpRotMatrix0x1202c0(player->orient, offset_mat);
    flmatMakeScale0x171d50(scale_mat, player->scale[0], player->scale[1], player->scale[2]);
    flmatMul0x172a30(offset_mat, offset_mat, scale_mat);
    cpApplyMatrix0x120370(offset_mat, distance, offset_vec);
    if (pl_flag_ck0x14ef60(player, PF_NO_ANIM_MOVE) == 0) {
        player->pos[0] = player->pos[0] + offset_vec[0];
        player->pos[1] = player->pos[1] + offset_vec[1];
        player->pos[2] = player->pos[2] + offset_vec[2];
    }
}

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_init0x125920);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_init_b0x125cb0);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_move0x125f10);

s32 frame_check0x1263f0(PLAYER_WORK* ply, s32 layer, f32 target_frame) {
    f32 cur;
    f32 end;
    f32 next;
    s32 looped;

    looped = 0;
    if (ply->anim_layers[0].blending != 0) {
        return 0;
    }
    
    cur = ply->anim_layers[layer].frame_now;
    end = ply->anim_layers[layer].frame_end;
    next = cur + ply->anim_layers[layer].frame_delta;
    if (next > end) {
        if (ply->anim_layers[layer].loops != 0) {
            looped = 1;
            next = ply->anim_layers[layer].frame_loop + (next - end);
        } else {
            next = end;
        }
    }
    if (!looped) {
        if ((target_frame >= cur) && (target_frame < next)) {
            return 1;
        }
    } 
    else if ((target_frame >= cur) && (next < end)){
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/main/motion", em_frame_check0x1264c0);

s32 frame_check20x126500(PLAYER_WORK* ply, s32 layer, f32 target_frame) {

    if (ply->anim_layers[0].blending != 0) {
        return 0;
    }
    if (target_frame <= ply->anim_layers[layer].frame_now) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/main/motion", em_frame_check20x126550);

s32 frame_check30x126560(PLAYER_WORK* ply, s32 layer, f32 target_frame, f32 target_2) {
    if ((frame_check20x126500(ply, layer, target_frame) != 0) && 
        (frame_check20x126500(ply, layer, target_2) == 0)) {
        return 1;
    }
    return 0;
}

INCLUDE_ASM("asm/nonmatchings/main/motion", em_frame_check30x1265d0);

INCLUDE_ASM("asm/nonmatchings/main/motion", move0x1265e0);
