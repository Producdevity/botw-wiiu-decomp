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

struct RigidBodyParam {
    BOTW_PAD(0x00, 0x2d4);
    gptr<const char> link_matrix;
    BOTW_PAD(0x2d8, 0x60);
};
BOTW_CHECK_SIZE(RigidBodyParam, 0x338);
BOTW_CHECK_OFFSET(RigidBodyParam, link_matrix, 0x2d4);

struct RigidBodySetParam : public agl::utl::ParameterList {
    static constexpr u32 kCtor = 0x038da704u;
    static constexpr u32 kRigidBodyParamCtor = 0x0349bcacu;
    static constexpr u32 kRigidBodyParamParse = 0x0349bd40u;

    static RigidBodySetParam* construct(RigidBodySetParam* self);
    s32 getNumRigidBodies() const;
    bool parse(const agl::utl::ResParameterList* res_list, sead::Heap* heap);

    be<s32> type_val;
    agl::utl::ParameterObj obj;
    BOTW_PAD(0x44, 0x14);
    agl::utl::Parameter<sead::SafeString> type;
    BOTW_PAD(0x6c, 0x0c);
    be<s32> num_val;
    BOTW_PAD(0x7c, 0x14);
    sead::Buffer<RigidBodyParam> rigid_bodies;
};
BOTW_CHECK_SIZE(RigidBodySetParam, 0x98);
BOTW_CHECK_OFFSET(RigidBodySetParam, type_val, 0x24);
BOTW_CHECK_OFFSET(RigidBodySetParam, obj, 0x28);
BOTW_CHECK_OFFSET(RigidBodySetParam, type, 0x58);
BOTW_CHECK_OFFSET(RigidBodySetParam, num_val, 0x78);
BOTW_CHECK_OFFSET(RigidBodySetParam, rigid_bodies, 0x90);

} // namespace ksys::phys
