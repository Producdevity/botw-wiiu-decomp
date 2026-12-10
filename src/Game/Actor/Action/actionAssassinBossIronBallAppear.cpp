// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAppear.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void AssassinBossIronBallAppear::loadParams_() {
    getStaticParam(&mIronBallNum_s, "IronBallNum");
    getStaticParam(&mCreateDist_s, "CreateDist");
    getStaticParam(&mBackDist_s, "BackDist");
    getStaticParam(&mTopOffsetY_s, "TopOffsetY");
    getStaticParam(&mBaseOffsetY_s, "BaseOffsetY");
    getStaticParam(&mIronBallPartsName_s, "IronBallPartsName");
    getStaticParam(&mUDLimit_s, "UDLimit");
}

void AssassinBossIronBallAppear::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const s32 count = mSpawnedFlags.mSize;
    for (s32 i = 0; i < count; ++i)
        detail::ptrOf(mSpawnedFlags.mBuffer)[i] = 0;
    mSpawnCount = 0;
    mFlags.set(Flag_Changeable);
}

void AssassinBossIronBallAppear::leave_() {}

bool AssassinBossIronBallAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487720u, 0x1048771cu, 0x1001dcd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001dc20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001dc10u>>(type);
}

BOTW_EXPORT(0x020eea84, &AssassinBossIronBallAppear::loadParams_);

BOTW_EXPORT(0x020ee19c, &AssassinBossIronBallAppear::enter_);
BOTW_EXPORT(0x020eea80, &AssassinBossIronBallAppear::leave_);
BOTW_EXPORT(0x020ef0b8, &AssassinBossIronBallAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
