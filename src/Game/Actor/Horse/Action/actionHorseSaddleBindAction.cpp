// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Horse/Action/actionHorseSaddleBindAction.h"

namespace uking::action {

void HorseSaddleBindAction::loadParams_() {
    botw::abi::call<void>(0x032d0290u, this); // base::loadParams_
    getDynamicParam(&mIsLeftBind_d, "IsLeftBind");
    getDynamicParam(&mIsRightBind_d, "IsRightBind");
    getDynamicParam(&mIsZelda_d, "IsZelda");
    getDynamicParam(&mRider_d, "Rider");
    getDynamicParam(&mHorse_d, "Horse");
}

bool HorseSaddleBindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fdecu, 0x10492d00u, 0x102a8c2cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048fde8u, 0x10492cfcu, 0x102a8c1cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102a8bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102a8becu>>(type);
}

bool HorseSaddleBindAction::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x032cfbe8u, this, heap);
}
void HorseSaddleBindAction::calc_() { botw::abi::tail_call<void>(0x032cfc2cu, this); }

BOTW_EXPORT(0x032cea80, &HorseSaddleBindAction::init_);
BOTW_EXPORT(0x032ced74, &HorseSaddleBindAction::calc_);
BOTW_EXPORT(0x032ceeb4, &HorseSaddleBindAction::loadParams_);

BOTW_EXPORT(0x032cea2c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x032cfb3cu>);
BOTW_EXPORT(0x032cf4e0, &HorseSaddleBindAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
