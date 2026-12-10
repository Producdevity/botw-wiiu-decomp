// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFishOnGround.h"

namespace uking::action {

bool FishOnGround::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488634u, 0x10488638u, 0x100466d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x100466c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x100466b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100466a8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10046698u>>(type);
}

void FishOnGround::calc_() { botw::abi::tail_call<void>(0x023fe96cu, this); }

void FishOnGround::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this);
    getStaticParam(&mASKey_s, "ASKey");
}

BOTW_EXPORT(0x021d20ec, &FishOnGround::loadParams_);
BOTW_EXPORT(0x021d209c, &FishOnGround::calc_);
BOTW_EXPORT(0x021d1f80, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021d2220, &FishOnGround::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
