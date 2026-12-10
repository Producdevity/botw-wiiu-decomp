// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionRemainsWaterBulletRevive.h"

namespace uking::action {

bool RemainsWaterBulletRevive::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a284u, 0x1048a280u, 0x10093908u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a27cu, 0x1048a278u, 0x100938f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a274u, 0x1048a270u, 0x100938e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100938d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100938c8u>>(type);
}

bool RemainsWaterBulletRevive::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0237de2cu, this, heap);
}

void RemainsWaterBulletRevive::loadParams_() {
    botw::abi::call<void>(0x0237de70u, this);
    getStaticParam(&mXLinkKey_s, "XLinkKey");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

BOTW_EXPORT(0x0237c300, &RemainsWaterBulletRevive::loadParams_);
BOTW_EXPORT(0x0237bfa8, &RemainsWaterBulletRevive::init_);
BOTW_EXPORT(0x0237bf54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0237ddd8u>);
BOTW_EXPORT(0x0237c748, &RemainsWaterBulletRevive::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
