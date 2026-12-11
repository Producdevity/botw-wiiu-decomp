// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAirOctaBurnReaction.h"
#include "Game/Actor/AI/aiGuest.h"

#include <cmath>

namespace uking::ai {

bool AirOctaBurnReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1c4u, 0x1048b1c8u, 0x100c7e24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100c7e14u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100c7e04u>>(type);
}

bool AirOctaBurnReaction::init_(sead::Heap* heap) { return true; }

void AirOctaBurnReaction::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    const bool ready =
        botw::abi::call<bool>(0x024c3d74u, this) && botw::abi::call<bool>(0x024c3ef0u, this);
    mState = ready ? 1 : 0;
    botw::abi::call<void>(0x024c4084u, this);
    const f32 change_rand = static_cast<f32>(*mChangeRandTime_s);
    mChangeTimer = randomF32(globalRandom()) * change_rand;
    const f32 disc_rand = static_cast<f32>(*mDisconnectRandTime_s);
    const f32 r2 = randomF32(globalRandom());
    mDisconnectTimer = std::fmaf(r2, disc_rand, static_cast<f32>(*mDisconnectTime_s));
}

void AirOctaBurnReaction::leave_() {}

void AirOctaBurnReaction::loadParams_() {
    getStaticParam(&mDisconnectTime_s, "DisconnectTime");
    getStaticParam(&mDisconnectRandTime_s, "DisconnectRandTime");
    getStaticParam(&mSingleBurnTime_s, "SingleBurnTime");
    getStaticParam(&mChangeRandTime_s, "ChangeRandTime");
    getAITreeVariable(&mAirOctaDataMgr_a, "AirOctaDataMgr");
}

BOTW_EXPORT(0x024c45b8, &AirOctaBurnReaction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024c3c94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024c3ce8, &AirOctaBurnReaction::init_);
BOTW_EXPORT(0x024c40cc, &AirOctaBurnReaction::enter_);
BOTW_EXPORT(0x024c43f8, &AirOctaBurnReaction::leave_);
BOTW_EXPORT(0x024c43fc, &AirOctaBurnReaction::loadParams_);

} // namespace uking::ai
