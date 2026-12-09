// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBackFlip.h"

namespace uking::action {

void BackFlip::loadParams_() {
    botw::abi::call<void>(0x020ec0a8u, this); // base::loadParams_
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mPosRestRatio_s, "PosRestRatio");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mNearGrHeight_s, "NearGrHeight");
    getAITreeVariable(&mRefPosVibrateChecker_a, "RefPosVibrateChecker");
}

bool BackFlip::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104877d8u, 0x104877d4u, 0x1001f86cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10486f4cu, 0x10486f50u, 0x1001f85cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1001f84cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1001f83cu>>(type);
}

BOTW_EXPORT(0x020f7dfc, &BackFlip::loadParams_);

BOTW_EXPORT(0x020f8760, &BackFlip::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
