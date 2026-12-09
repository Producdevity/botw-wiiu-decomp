// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "utility/aglParameterIO.h"

namespace ksys::res {

class Awareness : public agl::utl::IParameterIO {
  public:
    bool parse_(u8* data, u32 size, void* heap);

    BOTW_PAD(0x18c, 0xb4);
    agl::utl::IParameterObj mBasisObj;
    agl::utl::IParameterObj mSightObj;
    agl::utl::IParameterObj mHearingObj;
    agl::utl::IParameterObj mSenseObj;
    agl::utl::IParameterObj mWorryObj;

    agl::utl::Parameter<s32> contactpoint_num;
    agl::utl::Parameter<sead::FixedSafeString<32>> base_node_name;
    agl::utl::Parameter<bool> is_bind_rot;
    agl::utl::Parameter<bool> is_bind_pos;
    agl::utl::Parameter<sead::Vector3f> base_offset;
    agl::utl::Parameter<s32> base_dir;
    agl::utl::Parameter<s32> up_dir;
    agl::utl::Parameter<sead::FixedSafeString<32>> awareness_target;
    agl::utl::Parameter<f32> interest_lv1_radius;
    agl::utl::Parameter<f32> system_radius;
    agl::utl::Parameter<bool> invalidate_wheather_ratio;

    agl::utl::Parameter<s32> sight_buffer_num;
    agl::utl::Parameter<f32> sight_radius;
    agl::utl::Parameter<f32> sight_angle;
    agl::utl::Parameter<f32> sight_height_max;
    agl::utl::Parameter<f32> sight_height_min;
    agl::utl::Parameter<f32> sight_height_near_max;
    agl::utl::Parameter<f32> sight_height_near_min;
    agl::utl::Parameter<f32> sight_alert_radius;
    agl::utl::Parameter<f32> sight_alert_angle;
    agl::utl::Parameter<f32> sight_alert_height_max;
    agl::utl::Parameter<f32> sight_alert_height_min;
    agl::utl::Parameter<f32> sight_alert_height_near_max;
    agl::utl::Parameter<f32> sight_alert_height_near_min;
    agl::utl::Parameter<f32> sight_ignore_grass_radius;
    agl::utl::Parameter<s32> sight_delay_time_max;
    agl::utl::Parameter<f32> sight_ray_check_range_max;
    agl::utl::Parameter<sead::FixedSafeString<32>> sight_base_node_name;
    agl::utl::Parameter<bool> sight_far_use;
    agl::utl::Parameter<f32> sight_radius_far;
    agl::utl::Parameter<f32> sight_angle_far;

    agl::utl::Parameter<s32> hearing_buffer_num;
    agl::utl::Parameter<f32> hearing_radius;
    agl::utl::Parameter<f32> hearing_notice_level;
    agl::utl::Parameter<f32> hearing_alert_level;
    agl::utl::Parameter<f32> hearing_blind_angle;
    agl::utl::Parameter<f32> hearing_blind_margin_angle;
    agl::utl::Parameter<f32> hearing_reduce_ratio;
    agl::utl::Parameter<s32> hearing_delay_time_max;
    agl::utl::Parameter<sead::FixedSafeString<32>> hearing_base_node_name;

    agl::utl::Parameter<s32> sense_buffer_num;
    agl::utl::Parameter<sead::FixedSafeString<32>> sense_target;
    agl::utl::Parameter<f32> sense_radius_offset;
    agl::utl::Parameter<f32> sense_angle;
    agl::utl::Parameter<s32> sense_delay_time_max;
    agl::utl::Parameter<sead::FixedSafeString<32>> sense_base_node_name;

    agl::utl::Parameter<s32> worry_buffer_num;
    agl::utl::Parameter<f32> worry_radius;
    agl::utl::Parameter<s32> worry_delay_time_max;
    agl::utl::Parameter<sead::FixedSafeString<32>> worry_base_node_name;
};
BOTW_CHECK_OFFSET(Awareness, mBasisObj, 0x240);
BOTW_CHECK_OFFSET(Awareness, contactpoint_num, 0x2cc);

} // namespace ksys::res
