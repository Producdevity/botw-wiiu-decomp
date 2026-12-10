// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkAITreeValWeakPointTimer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkAITreeValWeakPointTimer::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887d4u, 0x104887d8u, 0x1004ae58u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1004ae48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004ae38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004ae28u>>(type);
}

bool ForkAITreeValWeakPointTimer::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}
void ForkAITreeValWeakPointTimer::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }

void ForkAITreeValWeakPointTimer::loadParams_() {
    botw::abi::call<void>(0x0221da1cu, this);
    getStaticParam(&mTimer_s, "Timer");
    getAITreeVariable(&mWeakPointCounter_a, "WeakPointCounter");
}

BOTW_EXPORT(0x021e3498, &ForkAITreeValWeakPointTimer::loadParams_);
BOTW_EXPORT(0x021e32e4, &ForkAITreeValWeakPointTimer::init_);
BOTW_EXPORT(0x021e3494, &ForkAITreeValWeakPointTimer::leave_);
BOTW_EXPORT(0x021e3290, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x021e35f4, &ForkAITreeValWeakPointTimer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021e3220,
            &constructActionWithPad<ForkAITreeValWeakPointTimer, 0x1004aebcu, 0x0221d928u, 0x8u>);

} // namespace uking::action
