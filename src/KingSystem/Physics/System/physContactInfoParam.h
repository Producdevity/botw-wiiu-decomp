// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include "basis/seadTypes.h"
#include "botw/abi.h"
#include "container/seadBuffer.h"
#include "utility/aglParameter.h"
#include "utility/aglParameterList.h"
#include "utility/aglResParameter.h"

namespace sead {
class Heap;
}

namespace ksys::phys {

struct ContactPointInfoParam {
    BOTW_PAD(0x00, 0x9c);
};
BOTW_CHECK_SIZE(ContactPointInfoParam, 0x9c);

struct CollisionInfoParam {
    BOTW_PAD(0x00, 0x8c);
};
BOTW_CHECK_SIZE(CollisionInfoParam, 0x8c);

struct ContactInfoParam : public agl::utl::ParameterList {
    static constexpr u32 kCtor = 0x038995e0u;
    static constexpr u32 kContactPointInfoCtor = 0x03899890u;
    static constexpr u32 kCollisionInfoCtor = 0x03899de8u;
    static constexpr u32 kFormatFixedStrFn = 0x0389a594u;

    static ContactInfoParam* construct(ContactInfoParam* self);
    bool parse(const agl::utl::ResParameterList* res_list, sead::Heap* heap);

    sead::Buffer<ContactPointInfoParam> contact_point_info;
    sead::Buffer<CollisionInfoParam> collision_info;
    agl::utl::ParameterObj obj;
    BOTW_PAD(0x50, 0x0c);
    be<s32> contact_point_info_num;
    BOTW_PAD(0x60, 0x0c);
    be<s32> collision_info_num;
};
BOTW_CHECK_SIZE(ContactInfoParam, 0x70);
BOTW_CHECK_OFFSET(ContactInfoParam, contact_point_info, 0x24);
BOTW_CHECK_OFFSET(ContactInfoParam, collision_info, 0x2c);
BOTW_CHECK_OFFSET(ContactInfoParam, obj, 0x34);
BOTW_CHECK_OFFSET(ContactInfoParam, contact_point_info_num, 0x5c);
BOTW_CHECK_OFFSET(ContactInfoParam, collision_info_num, 0x6c);

} // namespace ksys::phys
