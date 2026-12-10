#include "common.h"
#include "structs.h"
#include "main/motion.h"

AAN* aan_ofs_calc0x125730(AAN_CTR*, s32);
s32 aan_ctr_get0x1257d0(AAN_CTR*, s32);

s32* flCreateMotionSetHandle0x173b00(MOTION_SET*);
void flGetFrame0x16f790(FMS_FRAME*);
void flReleaseFrame0x16f7b0(FMS_FRAME*);
s32 plCreateMotionSetFromAAN0x18f370(MOTION_SET* set, u8* base, AAN* aan);
u8 Em_max_parts_get0x10b770(s32);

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

INCLUDE_ASM("asm/nonmatchings/main/motion", calc_velocity0x125820);

INCLUDE_ASM("asm/nonmatchings/main/motion", pl_velocity_sub0x125860);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_init0x125920);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_init_b0x125cb0);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_move0x125f10);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_check0x1263f0);

INCLUDE_ASM("asm/nonmatchings/main/motion", em_frame_check0x1264c0);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_check20x126500);

INCLUDE_ASM("asm/nonmatchings/main/motion", em_frame_check20x126550);

INCLUDE_ASM("asm/nonmatchings/main/motion", frame_check30x126560);

INCLUDE_ASM("asm/nonmatchings/main/motion", em_frame_check30x1265d0);

INCLUDE_ASM("asm/nonmatchings/main/motion", move0x1265e0);
