#include "common.h"
#include "lib/AcrSDK/common/plaan.h"

//protos
f32 plGetFcurveEndTime0x192fb0(MOTION_HOLDER*);

//vars
void* base_addr0x38a308;

void plFCVSetBaseAddress0x192e30(void* ptr)
{
	base_addr0x38a308 = ptr;
}

//usually called with args X, 0, 0, 0, 1, 1, 0?
//https://www.cubic.org/docs/hermite.htm
f32 plFCVFcurveInterpolateHermite0x192e40(f32 scale_degree, f32 start_point, f32 scale_start, f32 start_tangent, f32 end_point, f32 scale_end, f32 end_tangent) {
    f32 s_p, s_l; //scale
    f32 s_l2, s_p2; //scale squared
    f32 p2l1, p3l2;
    f32 p3l3_2, p2l2_3;
    f32 h0, h1, h2, h3; //interpolation funcs
    
    s_p = scale_degree - scale_start; //scale progress
    s_l = 1.0f / (scale_end - scale_start); //scale left
    
    s_p2 = s_p * s_p;
    s_l2 = s_l * s_l;
    
    p2l1 = s_p2 * s_l;
    p3l2 = s_p2 *  s_p * s_l2;
    p3l3_2 = 2.0f * p3l2 * s_l;
    p2l2_3 = 3.0f * s_p2 * s_l2;

    h0 = p3l3_2 - p2l2_3 + 1.0f;
    h1 = -p3l3_2 + p2l2_3;
    h2 = p3l2 - p2l1 - p2l1 + s_p;
    h3 = p3l2 - p2l1;
    
    return start_point * h0 + end_point * h1 + start_tangent * h2 + end_tangent * h3;
}

f32 plGetFcurveStartTime0x192ec0(MOTION_HOLDER* motion) {
    u8 format;
    void* data;
    f32 ret;

    format = motion->fcv_format;
    data = (void*)((s32)motion->fcv_data + (s32)base_addr0x38a308);
    switch (format) {
    case FCV_DUMMY:
        ret = 0.0f;
        break;
    case FCV_LINEAR:
        ret = ((FCV_DATA_LINEAR*)data)->time;
        break;
    case FCV_HERMITE:
        ret = ((FCV_DATA_HERMITE*)data)->time;
        break;
    case FCV_COMPLEX:
        ret = ((FCV_DATA_COMPLEX*)data)->time;
        break;
    case FCV_DUMMY_SHORT:
        ret = 0.0f;
        break;
    case FCV_LINEAR_SHORT:
        ret = (s16)((FCV_DATA_LINEAR_SHORT*)data)->time;
        break;
    case FCV_HERMITE_SHORT:
        ret = (s16)((FCV_DATA_HERMITE_SHORT*)data)->time;
        break;
    case FCV_COMPLEX_SHORT:
        ret = (s16)((FCV_DATA_COMPLEX_SHORT*)data)->time;
        break;
    }
    return ret;
}

f32 plGetFcurveTime0x192fa0(MOTION_HOLDER* motion){
	return plGetFcurveEndTime0x192fb0(motion);
}

f32 plGetFcurveEndTime0x192fb0(MOTION_HOLDER* motion) {
    u8 format;
    void* data;
    f32 ret;

    format = motion->fcv_format;
    data = (void*)((s32)motion->fcv_data + (s32)base_addr0x38a308);
    switch (format) {
    case FCV_DUMMY:
        ret = 0.0f;
        break;
    case FCV_LINEAR:
        ret = ((FCV_DATA_LINEAR*)data+motion->point_count-1)->time;
        break;
    case FCV_HERMITE:
        ret = ((FCV_DATA_HERMITE*)data+motion->point_count-1)->time;
        break;
    case FCV_COMPLEX:
        ret = ((FCV_DATA_COMPLEX*)data+motion->point_count-1)->time;
        break;
    case FCV_DUMMY_SHORT:
        ret = 0.0f;
        break;
    case FCV_LINEAR_SHORT:
        ret = (s16)((FCV_DATA_LINEAR_SHORT*)data+motion->point_count-1)->time;
        break;
    case FCV_HERMITE_SHORT:
        ret = (s16)((FCV_DATA_HERMITE_SHORT*)data+motion->point_count-1)->time;
        break;
    case FCV_COMPLEX_SHORT:
        ret = (s16)((FCV_DATA_COMPLEX_SHORT*)data+motion->point_count-1)->time;
        break;
    }
    return ret;
}
