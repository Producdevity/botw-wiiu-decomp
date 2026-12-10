// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#pragma once

#include <new>

#include "KingSystem/Physics/Cloth/physClothParam.h"
#include "utility/aglParameterIO.h"

namespace ksys::phys {

struct RagdollConfig : public agl::utl::IParameterIO {
    static constexpr u32 kVtable = 0x102b3cc8u;
    static constexpr u32 kArrayVtable = 0x102b3d30u;
    static constexpr u32 kParamF32Vtable = 0x102b3524u;
    static constexpr u32 kConstructArrayFn = 0x0420cbd8u;
    static constexpr u32 kImpactImpulseInfoCtor = 0x0333f9bcu;
    static constexpr u32 kFormatFixedSafeString128 = 0x033401b0u;

    struct ImpactImpulseInfo {
        BOTW_PAD(0x00, 0x1340);
    };
    BOTW_CHECK_SIZE(ImpactImpulseInfo, 0x1340);

    RagdollConfig();

    gptr<const void> mImpactArrayVtable;
    ImpactImpulseInfo mImpactImpulseInfo[2];
    PhysParameterObj mObj;
    agl::utl::Parameter<f32> mImpulseUseRate;
    agl::utl::Parameter<f32> mImpulsePower;
    agl::utl::Parameter<f32> mLargeAttackRate;
    agl::utl::Parameter<f32> mBlastOffAttackRateSmall;
    agl::utl::Parameter<f32> mBlastOffAttackRateLarge;
    agl::utl::Parameter<f32> mSpecialAttackRate;
};
BOTW_CHECK_SIZE(RagdollConfig, 0x288c);
BOTW_CHECK_OFFSET(RagdollConfig, mImpactImpulseInfo, 0x190);
BOTW_CHECK_OFFSET(RagdollConfig, mObj, 0x2810);
BOTW_CHECK_OFFSET(RagdollConfig, mImpulseUseRate, 0x282c);
BOTW_CHECK_OFFSET(RagdollConfig, mSpecialAttackRate, 0x287c);

RagdollConfig* constructRagdollConfig(RagdollConfig* self);

} // namespace ksys::phys
