// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLookAtObjectSeachAwareness.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void LookAtObjectSeachAwareness::loadParams_() {
    botw::abi::call<void>(0x022e78a4u, this); // base::loadParams_
    getDynamicParam(&mIsRetrySearchBaseProc_d, "IsRetrySearchBaseProc");
}

bool LookAtObjectSeachAwareness::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899b8u, 0x104899b4u, 0x1007a428u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899acu, 0x104899b0u, 0x1007a418u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x1007a408u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x1007a3f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1007a3d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007a3c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007a3b8u>>(type);
}

bool LookAtObjectSeachAwareness::oneShot_() {
    return botw::abi::tail_call<bool>(0x022e76a0u, this);
}
bool LookAtObjectSeachAwareness::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x022e78a0u, this, heap);
}

BOTW_EXPORT(0x022e7fd4, &LookAtObjectSeachAwareness::oneShot_);
BOTW_EXPORT(0x022e7fd8, &LookAtObjectSeachAwareness::init_);
BOTW_EXPORT(0x022e7fdc, &LookAtObjectSeachAwareness::loadParams_);

BOTW_EXPORT(0x022e7f80, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022e764cu>);
BOTW_EXPORT(0x022e8ca8, &LookAtObjectSeachAwareness::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x022e7f14,
            &constructActionWithPad<LookAtObjectSeachAwareness, 0x1007a474u, 0x022e75e8u, 0x70u>);

} // namespace uking::action
