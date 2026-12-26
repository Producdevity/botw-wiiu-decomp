// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <new>

#include "KingSystem/Physics/Cloth/physClothParam.h"
#include "prim/seadSafeString.h"
#include "utility/aglParameter.h"

namespace ksys::phys {

struct RagdollParam : public PhysParameterObj {
    static constexpr u32 kVtable = 0x10321f24u;
    static constexpr u32 kParamStrVtable = 0x10321e50u;
    static constexpr u32 kStemVtable = 0x10321e18u;
    static constexpr u32 kSafeStringAssign = 0x030b0cb8u;
    static constexpr u32 kBufferedAssureTerm = 0x030b0fbcu;
    static constexpr u32 kPathGetFileName = 0x0309a750u;
    static constexpr u32 kFileExtension = 0x10321f1cu;

    RagdollParam();
    void postRead_();

    agl::utl::Parameter<sead::SafeString> contact_point_info;
    agl::utl::Parameter<sead::SafeString> collision_info;
    agl::utl::Parameter<sead::SafeString> ragdoll_setup_file_path;
    sead::FixedSafeString<32> ragdoll_setup_file_stem;
};
BOTW_CHECK_SIZE(RagdollParam, 0x84);
BOTW_CHECK_OFFSET(RagdollParam, contact_point_info, 0x1c);
BOTW_CHECK_OFFSET(RagdollParam, collision_info, 0x30);
BOTW_CHECK_OFFSET(RagdollParam, ragdoll_setup_file_path, 0x44);
BOTW_CHECK_OFFSET(RagdollParam, ragdoll_setup_file_stem, 0x58);

RagdollParam* constructRagdollParam(RagdollParam* self);

} // namespace ksys::phys
