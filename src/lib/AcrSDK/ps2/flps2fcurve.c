#include "common.h"
#include "lib/AcrSDK/common/plaan.h"

//bss
void* base_addr0x38a258;

//protos
f32 flFCVGetValueComplex0x170420(f32, MOTION_HOLDER*, s16*);
f32 flFCVGetValueComplexShort0x170680(f32, MOTION_HOLDER*, s16*);
f32 flFCVGetValueHermite0x170390(f32, MOTION_HOLDER*, s16*);
f32 flFCVGetValueHermiteShort0x1705b0(f32, MOTION_HOLDER*, s16*);
f32 flFCVGetValueLinear0x170300(f32, MOTION_HOLDER*, s16*);
f32 flFCVGetValueLinearShort0x170500(f32, MOTION_HOLDER*, s16*);
f32 flFCVFcurveInterpolateHermite0x171160(f32, f32, f32, f32, f32, f32, f32);
f32 flFCVFcurveInterpolateLinear0x1710e0(f32, f32, f32, f32, f32);
s16 flFCVSeekFcurveKeyLinear0x1707e0(MOTION_HOLDER*, FCV_DATA_LINEAR**, FCV_DATA_LINEAR**, s16, f32);
s16 flFCVSeekFcurveKeyHermite0x170940(MOTION_HOLDER*, FCV_DATA_HERMITE**, FCV_DATA_HERMITE**, s16, f32);
s16 flFCVSeekFcurveKeyComplex0x170aa0(MOTION_HOLDER*, FCV_DATA_COMPLEX**, FCV_DATA_COMPLEX**, s16, f32);
s16 flFCVSeekFcurveKeyLinearShort0x170c10(MOTION_HOLDER*, FCV_DATA_LINEAR_SHORT**, FCV_DATA_LINEAR_SHORT**, s16, f32);
s16 flFCVSeekFcurveKeyHermiteShort0x170da0(MOTION_HOLDER*, FCV_DATA_HERMITE_SHORT**, FCV_DATA_HERMITE_SHORT**, s16, f32);
s16 flFCVSeekFcurveKeyComplexShort0x170f30(MOTION_HOLDER*, FCV_DATA_COMPLEX_SHORT**, FCV_DATA_COMPLEX_SHORT**, s16, f32);


flFCVSetBaseAddress0x170230(void* ptr){
	base_addr0x38a258 = ptr;
}

f32 flFCVGetValue20x170240(f32 time, MOTION_HOLDER* mot, s16* keyframe) {
    f32 ret;

    switch (mot->fcv_format) {
    case FCV_LINEAR:
        ret = flFCVGetValueLinear0x170300(time, mot, keyframe);
        break;
    case FCV_HERMITE:
        ret = flFCVGetValueHermite0x170390(time, mot, keyframe);
        break;
    case FCV_COMPLEX:
        ret = flFCVGetValueComplex0x170420(time, mot, keyframe);
        break;
    case FCV_LINEAR_SHORT:
        ret = flFCVGetValueLinearShort0x170500(time, mot, keyframe);
        break;
    case FCV_HERMITE_SHORT:
        ret = flFCVGetValueHermiteShort0x1705b0(time, mot, keyframe);
        break;
    case FCV_COMPLEX_SHORT:
        ret = flFCVGetValueComplexShort0x170680(time, mot, keyframe);
        break;
    }
    return ret;
}

f32 flFCVGetValueLinear0x170300(f32 time, MOTION_HOLDER* mot, s16* keyframe) {
    FCV_DATA_LINEAR* key1;
    FCV_DATA_LINEAR* key2;

    key1 = NULL;
    key2 = NULL;
    *keyframe = flFCVSeekFcurveKeyLinear0x1707e0(mot, &key1, &key2, *keyframe, time);
    if (key2 == NULL) {
        return key1->value;
    }
    return flFCVFcurveInterpolateLinear0x1710e0(time, key1->value, key1->time, key2->value, key2->time);
}

f32 flFCVGetValueHermite0x170390(f32 time, MOTION_HOLDER* mot, s16* keyframe) {
    FCV_DATA_HERMITE* key1;
    FCV_DATA_HERMITE* key2;

    key1 = NULL;
    key2 = NULL;
    *keyframe = flFCVSeekFcurveKeyHermite0x170940(mot, &key1, &key2, *keyframe, time);
    if (key2 == NULL) {
        return key1->value;
    }
    return flFCVFcurveInterpolateHermite0x171160(time, key1->value, key1->time, key1->handle_r, key2->value, key2->time, key2->handle_l);
}

f32 flFCVGetValueComplex0x170420(f32 time, MOTION_HOLDER* mot, s16* keyframe) {
    FCV_DATA_COMPLEX* key1;
    FCV_DATA_COMPLEX* key2;

    key1 = NULL;
    key2 = NULL;
    *keyframe = flFCVSeekFcurveKeyComplex0x170aa0(mot, &key1, &key2, *keyframe, time);
    if (key2 == NULL) {
        return key1->value;
    }
    
    switch (key1->type) {
    case 0x10000: //todo constants
        return flFCVFcurveInterpolateLinear0x1710e0(time, key1->value, key1->time, key2->value, key2->time);
    case 0x20000:
        return flFCVFcurveInterpolateHermite0x171160(time, key1->value, key1->time, key1->handle_r, key2->value, key2->time, key2->handle_l);
    default:
        return 0.0f;
    }
}

f32 flFCVGetValueLinearShort0x170500(f32 time, MOTION_HOLDER* mot, s16* keyframe) {
    FCV_DATA_LINEAR_SHORT* key1;
    FCV_DATA_LINEAR_SHORT* key2;

    key1 = NULL;
    key2 = NULL;
    *keyframe = flFCVSeekFcurveKeyLinearShort0x170c10(mot, &key1, &key2, *keyframe, time);
    if (key2 == NULL) {
        return key1->value;
    }
    return flFCVFcurveInterpolateLinear0x1710e0(time, (f32)key1->value, (f32)key1->time, (f32)key2->value, (f32)key2->time);
}

f32 flFCVGetValueHermiteShort0x1705b0(f32 time, MOTION_HOLDER* mot, s16* keyframe) {
    FCV_DATA_HERMITE_SHORT* key1;
    FCV_DATA_HERMITE_SHORT* key2;

    key1 = NULL;
    key2 = NULL;
    *keyframe = flFCVSeekFcurveKeyHermiteShort0x170da0(mot, &key1, &key2, *keyframe, time);
    if (key2 == NULL) {
        return key1->value;
    }
    return flFCVFcurveInterpolateHermite0x171160(time, (f32)key1->value, (f32)key1->time, (f32)key1->handle_r, (f32)key2->value, (f32)key2->time, (f32)key2->handle_l);
}

f32 flFCVGetValueComplexShort0x170680(f32 time, MOTION_HOLDER* mot, s16* keyframe) {
    FCV_DATA_COMPLEX_SHORT* key1;
    FCV_DATA_COMPLEX_SHORT* key2;

    key1 = NULL;
    key2 = NULL;
    *keyframe = flFCVSeekFcurveKeyComplexShort0x170f30(mot, &key1, &key2, *keyframe, time);
    if (key2 == NULL) {
        return key1->value;
    }
    
    switch (key1->type) {
    case 0x10000:
        return flFCVFcurveInterpolateLinear0x1710e0(time, (f32) key1->value, (f32) key1->time, (f32) key2->value, (f32) key2->time);
    case 0x20000:
        return flFCVFcurveInterpolateHermite0x171160(time, (f32) key1->value, (f32) key1->time, (f32) key1->handle_r, (f32) key2->value, (f32) key2->time, (f32) key2->handle_l);
    default:
        return 0.0f;
    }
}

s16 flFCVSeekFcurveKeyLinear0x1707e0(MOTION_HOLDER* mot, FCV_DATA_LINEAR** key1, FCV_DATA_LINEAR** key2, s16 target_key, f32 target_time) {
    f32 keytime;
    u16 points;
    FCV_DATA_LINEAR* fcv;

    fcv = (FCV_DATA_LINEAR*)((s32)mot->fcv_data + (s32)base_addr0x38a258);
    *key1 = NULL;
    *key2 = NULL;
    if (target_time <= fcv->time || 
        mot->point_count == 1) {
        *key1 = fcv;
        *key2 = NULL;
        return 0;
    }
    points = mot->point_count;
    if (target_time >= (fcv + points - 1)->time) {
        *key1 = fcv + (points - 1);
        *key2 = NULL;
        return mot->point_count - 1;
    }
    
    if (target_key < 0) {
        target_key = 0;
    } else if (target_key >= points) {
        target_key = points - 1;
    }
    fcv = fcv + target_key;
    do {
        keytime = fcv->time;
        if (keytime == target_time) {
            *key1 = fcv;
            *key2 = NULL;
            return target_key;
        }
        if ((keytime < target_time) && (target_time < (fcv+1)->time)) {
            *key1 = fcv;
            *key2 = fcv + 1;
            return target_key;
        }
        if (target_time < keytime) {
            fcv--;
            target_key--;
        } else {
            fcv++;
            target_key++;
        }
    } while(true);
}

s16 flFCVSeekFcurveKeyHermite0x170940(MOTION_HOLDER* mot, FCV_DATA_HERMITE** key1, FCV_DATA_HERMITE** key2, s16 target_key, f32 target_time) {
    s32 points;
    FCV_DATA_HERMITE* fcv;

    fcv = (FCV_DATA_HERMITE*)((s32)mot->fcv_data + (s32)base_addr0x38a258); //start with first
    *key1 = NULL;
    *key2 = NULL;
    if (target_time <= fcv->time || //if time is after first key
        mot->point_count == 1) { //or only one key
        *key1 = fcv; //return only key
        *key2 = NULL;
        return 0; //keynum zero
    }
    points = mot->point_count;
    if (target_time >= (fcv + points - 1)->time) { //after final key?
        *key1 = fcv + (points - 1); //return last key
        *key2 = NULL; //no next
        return mot->point_count - 1; //keynum last
    }
    
    if (target_key < 0) { //if too small,
        target_key = 0; //set to first
    } else if (target_key >= points) { //if too big,
        target_key = points - 1; //set to last
    }
    fcv = fcv + target_key; //start with passed keyframe's data
    do {
        if (fcv->time == target_time) { //right on the frame?
            *key1 = fcv; //return the key
            *key2 = NULL; //no second
            return target_key; //pass back the keynum
        }
        if ((fcv->time < target_time) && (target_time < (fcv+1)->time)) { //between this frame and next?
            *key1 = fcv; //return key
            *key2 = fcv + 1; //return next
            return target_key; //pass back keynum
        }
        if (target_time < fcv->time) { //if key time too late,
            target_key--; //go back a key
            fcv--;
        } else { //if key too early, 
            target_key++; //go forward a key
            fcv++;
        }
    } while(true);
}

s16 flFCVSeekFcurveKeyComplex0x170aa0(MOTION_HOLDER* mot, FCV_DATA_COMPLEX** key1, FCV_DATA_COMPLEX** key2, s16 target_key, f32 target_time) {
    u16 points;
    FCV_DATA_COMPLEX* fcv;
    
    fcv = (FCV_DATA_COMPLEX*)((s32)mot->fcv_data + (s32)base_addr0x38a258);
    *key1 = NULL;
    *key2 = NULL;
    if (target_time <= fcv->time ||
       mot->point_count == 1) {
        *key1 = fcv;
        *key2 = NULL;
        return 0;
    }
    
    points = mot->point_count;
    if (target_time >= (points + fcv - 1)->time) {
        *key1 = fcv + (points - 1);
        *key2 = NULL;
        return mot->point_count - 1;
    }
    if (target_key < 0) {
        target_key = 0;
    } else if (target_key >= points) {
        target_key = points - 1;
    }
    fcv = fcv + target_key;
    do {
        if (fcv->time == target_time) {
            *key1 = fcv;
            *key2 = NULL;
            return target_key;
        }
        if ((fcv->time < target_time) && (target_time < (fcv+1)->time)) {
            *key1 = fcv;
            *key2 = fcv + 1;
            return target_key;
        }
        if (target_time < fcv->time) {
            fcv--;
            target_key--;
        } else {
            fcv++;
            target_key++;
        }
    } while(true);
}

s16 flFCVSeekFcurveKeyLinearShort0x170c10(MOTION_HOLDER* mot, FCV_DATA_LINEAR_SHORT** key1, FCV_DATA_LINEAR_SHORT** key2, s16 target_key, f32 target_time) {
    u16 points;
    FCV_DATA_LINEAR_SHORT* fcv;

    fcv = (FCV_DATA_LINEAR_SHORT*)((s32)mot->fcv_data + (s32)base_addr0x38a258);
    *key1 = NULL;
    *key2 = NULL;
    if ((target_time <= fcv->time) || 
        mot->point_count == 1) {
        *key1 = fcv;
        *key2 = NULL;
        return 0;
    }
    points = mot->point_count;
    if (!(target_time < (points + fcv - 1)->time)) {
        *key1 = fcv + (points - 1);
        *key2 = NULL;
        return mot->point_count - 1;
    }
    if (target_key < 0) {
        target_key = 0;
    } else if (target_key >= points) {
        target_key = points - 1;
    }
    fcv = fcv + target_key;
    do {
        if (fcv->time == target_time) {
            *key1 = fcv;
            *key2 = NULL;
            return target_key;
        }
        if ((fcv->time < target_time) && (target_time < (fcv+1)->time)) {
            *key1 = fcv;
            *key2 = fcv + 1;
            return target_key;
        }
        if (target_time < fcv->time) {
            fcv--;
            target_key--;
        } else {
            fcv++;
            target_key++;
        }
    } while(true);
}

s16 flFCVSeekFcurveKeyHermiteShort0x170da0(MOTION_HOLDER* mot, FCV_DATA_HERMITE_SHORT** key1, FCV_DATA_HERMITE_SHORT** key2, s16 target_key, f32 target_time) {
    u16 points;
    FCV_DATA_HERMITE_SHORT* fcv;

    fcv = (FCV_DATA_HERMITE_SHORT*)((s32)mot->fcv_data + (s32)base_addr0x38a258);
    *key1 = NULL;
    *key2 = NULL;
    if (target_time <= fcv->time || 
        mot->point_count == 1) {
        *key1 = fcv;
        *key2 = NULL;
        return 0;
    }
    points = mot->point_count;
    if (target_time >= (fcv + points - 1)->time) {
        *key1 = fcv + (points - 1);
        *key2 = NULL;
        return mot->point_count - 1;
    }
    if (target_key < 0) {
        target_key = 0;
    } else if (target_key >= points) {
        target_key = points - 1;
    }
    fcv = fcv + target_key;
    do {
        if (fcv->time == target_time) {
            *key1 = fcv;
            *key2 = NULL;
            return target_key;
        }
        if ((fcv->time < target_time) && (target_time < (fcv+1)->time)) {
            *key1 = fcv;
            *key2 = fcv + 1;
            return target_key;
        }
        if (target_time < fcv->time) {
            fcv--;
            target_key--;
        } else {
            fcv++;
            target_key++;
        }
    } while(true);
}

s16 flFCVSeekFcurveKeyComplexShort0x170f30(MOTION_HOLDER* mot, FCV_DATA_COMPLEX_SHORT** key1, FCV_DATA_COMPLEX_SHORT** key2, s16 target_key, f32 target_time) {
    u16 points;
    FCV_DATA_COMPLEX_SHORT* fcv;

    fcv = (FCV_DATA_COMPLEX_SHORT*)((s32)mot->fcv_data + (s32)base_addr0x38a258);
    *key1 = NULL;
    *key2 = NULL;
    if (target_time <= fcv->time || 
        mot->point_count == 1) {
        *key1 = fcv;
        *key2 = NULL;
        return 0;
    }
    points = mot->point_count;
    if (target_time >= (points + fcv - 1)->time) {
        *key1 = fcv + (points - 1);
        *key2 = NULL;
        return mot->point_count - 1;
    }
    if (target_key < 0) {
        target_key = 0;
    } else if (target_key >= points) {
        target_key = points - 1;
    }
    fcv = fcv + target_key;
    do {
        if (fcv->time == target_time) {
            *key1 = fcv;
            *key2 = NULL;
            return target_key;
        }
        if ((fcv->time < target_time) && (target_time < (fcv + 1)->time)) {
            *key1 = fcv;
            *key2 = fcv + 1;
            return target_key;
        }
        if (target_time < fcv->time) {
            fcv--;
            target_key--;
        } else {
            fcv++;
            target_key++;
        }
    } while(true);
}

f32 flFCVFcurveInterpolateLinear0x1710e0(f32 target_time, f32 key1_val, f32 key1_time, f32 key2_val, f32 key2_time) {
    f32 ret;
    asm("
        mfc1       $t0, %1
        qmtc2.ni   $t0, $vf3 //target_time
        mfc1       $t0, %3
        qmtc2.ni   $t0, $vf4 //key1_time
        mfc1       $t0, %5
        qmtc2.ni   $t0, $vf5 //key2_time
        mfc1       $t0, %2
        qmtc2.ni   $t0, $vf6 //key1_val
        mfc1       $t0, %4
        qmtc2.ni   $t0, $vf7 //key2_val
        
        vsub.x     $vf8, $vf5, $vf4
        vdiv       Q, $vf0w, $vf8x //Q is 1/(delta time)
        vsub.x     $vf9, $vf7, $vf6 //vf9 is delta value
        vmul.x     $vf10, $vf5, $vf6
        vmul.x     $vf11, $vf4, $vf7
        vsub.x     $vf10, $vf10, $vf11 //vf10 is 2t1v - 1t2v
        vwaitq
        vmulq.x    $vf9, $vf9, Q //vf9 is value per time
        vmulq.x    $vf10, $vf10, Q
        vmul.x     $vf4, $vf9, $vf3 //vf4 is target value
        vadd.x     $vf4, $vf4, $vf10 //multiply value by cross product (magnitude)
        qmfc2.ni   $t0, $vf4
        mtc1       $t0, %0 //return
        //jr         $ra
        " : "=f"(ret) : "f"(target_time), "f"(key1_val), "f"(key1_time), "f"(key2_val), "f"(key2_time)
    );
    return ret;
}

f32 flFCVFcurveInterpolateHermite0x171160(f32 target_time, f32 key1_val, f32 key1_time, f32 key1_r_handle, f32 key2_val, f32 key2_time, f32 key2_l_handle) {
    f32 ret;
    asm("
        mfc1       $t0, %1
        qmtc2.ni   $t0, $vf3 //target time
        mfc1       $t0, %3
        qmtc2.ni   $t0, $vf4 //key1 time
        mfc1       $t0, %6
        qmtc2.ni   $t0, $vf5 //key2 time
        mfc1       $t0, %2
        qmtc2.ni   $t0, $vf6 //key1 val
        mfc1       $t0, %5
        qmtc2.ni   $t0, $vf7 //key2 val
        mfc1       $t0, %4
        qmtc2.ni   $t0, $vf8 //key1 right handle
        mfc1       $t0, %7
        qmtc2.ni   $t0, $vf2 //key2 left handle
    
        vsub.x     $vf9, $vf3, $vf4 //relative time target
        vsub.x     $vf10, $vf5, $vf4 //relative time span
        vdiv       Q, $vf0w, $vf10x //invert?
        vwaitq
        vaddq.x    $vf10, $vf0, Q  //span
        vmul.x     $vf11, $vf10, $vf10 //span squared
        vmul.x     $vf12, $vf9, $vf9 //target squared
    
        vmul.x     $vf13, $vf12, $vf10 //vf13 is t2s1
    
        vmul.x     $vf14, $vf12, $vf9
        vmul.x     $vf14, $vf14, $vf11 //vf14 is t3s2
    
        vaddw.x    $vf1, $vf0, $vf0w
        vadd.x     $vf1, $vf1, $vf1 //2
        vmul.x     $vf15, $vf1, $vf14
        vmul.x     $vf15, $vf15, $vf10 //vf15 is 2t3s3
    
        vaddw.x    $vf1, $vf1, $vf0w //3
        vmul.x     $vf16, $vf1, $vf12
        vmul.x     $vf16, $vf16, $vf11 //3t2s2
    
        vsub.x     $vf17, $vf15, $vf16
        vaddw.x    $vf17, $vf17, $vf0w //h0 is 2t3s3 - 3t2s2 + 1
    
        vmul.x     $vf17, $vf6, $vf17 //h0 * key1 val
    
        vsub.x     $vf18, $vf16, $vf15 //h1 is 3t2s2 - 2t3s3
        
        vmul.x     $vf18, $vf7, $vf18 //h1 * key2 val
        vadd.x     $vf17, $vf17, $vf18 //sum
    
        vsub.x     $vf18, $vf14, $vf13
        vsub.x     $vf18, $vf18, $vf13
        vadd.x     $vf18, $vf18, $vf9 //h2 is t3s2 - 2t2s1 + t
    
        vmul.x     $vf18, $vf8, $vf18 //h2 * key1 right handle
        vadd.x     $vf17, $vf17, $vf18 //sum
    
        vsub.x     $vf18, $vf14, $vf13 //h3 is t3s2 - t2s1
    
        vmul.x     $vf18, $vf2, $vf18 //h3 * key2 left handle
        vadd.x     $vf17, $vf17, $vf18 //sum
    
        qmfc2.ni   $t0, $vf17
        mtc1       $t0, %0 //load back into fpu
        //jr         $ra
    " : "=f"(ret) : "f"(target_time), 
    "f"(key1_val), "f"(key1_time), "f"(key1_r_handle), 
    "f"(key2_val), "f"(key2_time), "f"(key2_l_handle) );
    return ret;
}
