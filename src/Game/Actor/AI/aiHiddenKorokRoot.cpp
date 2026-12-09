// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHiddenKorokRoot.h"

namespace uking::ai {

bool HiddenKorokRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c570u, 0x1048c56cu, 0x1010df7cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010df04u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010def4u>>(type);
}

void HiddenKorokRoot::loadParams_() {
    getStaticParam(&mPainTalkHitSpeed_s, "PainTalkHitSpeed");
    getStaticParam(&mPainTalkDistance_s, "PainTalkDistance");
    getMapUnitParam(&mKorokEventStartWaitFrame_m, "KorokEventStartWaitFrame");
    getMapUnitParam(&mIsAppearCheck_m, "IsAppearCheck");
    getMapUnitParam(&mPlacementType_m, "PlacementType");
    getMapUnitParam(&mIsHiddenKorokLiftAppear_m, "IsHiddenKorokLiftAppear");
    getMapUnitParam(&mIsInvisibleKorok_m, "IsInvisibleKorok");
}

BOTW_EXPORT(0x026ab4f4, &HiddenKorokRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026aa618, &HiddenKorokRoot::loadParams_);

} // namespace uking::ai
