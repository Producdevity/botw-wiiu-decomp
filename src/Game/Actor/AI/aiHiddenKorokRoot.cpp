// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHiddenKorokRoot.h"

#include "Game/Actor/AI/aiGuest.h"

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

bool HiddenKorokRoot::handleMessage_(const ksys::Message& msg) {
    if (msgType(msg) != 0x01800010u)
        return false;
    void* actor = rawPtr(mActor);
    if (void* sub = rawPtr(fieldAt<gptr<u8>>(actor, 0x404u)); sub != nullptr)
        fieldAt<u8>(sub, 0xaeu) = 0u;
    botw::abi::call<void>(0x0383ec68u, actor, 0x1au, 0u, 0u);
    botw::abi::call<void>(0x026a9158u, this);
    return true;
}

BOTW_EXPORT(0x026ab4f4, &HiddenKorokRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026aa618, &HiddenKorokRoot::loadParams_);
BOTW_EXPORT(0x026aa72c, &HiddenKorokRoot::handleMessage_);

} // namespace uking::ai
