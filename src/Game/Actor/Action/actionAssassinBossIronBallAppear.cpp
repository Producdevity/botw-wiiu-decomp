// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionAssassinBossIronBallAppear.h"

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

void AssassinBossIronBallAppear::leave_() {}

bool AssassinBossIronBallAppear::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487720u, 0x1048771cu, 0x1001dcd8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001dc20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001dc10u>>(type);
}

BOTW_EXPORT(0x020eea84, &AssassinBossIronBallAppear::loadParams_);

BOTW_EXPORT(0x020eea80, &AssassinBossIronBallAppear::leave_);
BOTW_EXPORT(0x020ef0b8, &AssassinBossIronBallAppear::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
