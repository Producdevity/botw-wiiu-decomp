// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkTimer.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkTimer::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104881a0u, 0x104881a4u, 0x1005a9d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10488198u, 0x1048819cu, 0x1005a9c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x1005a9b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005a9a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005a990u>>(type);
}

void ForkTimer::loadParams_() {
    botw::abi::call<void>(0x02225ab0u, this);
    getStaticParam(&mWaitFrame_s, "WaitFrame");
    getStaticParam(&mWaitFrameRand_s, "WaitFrameRand");
}

BOTW_EXPORT(0x02225540, &ForkTimer::loadParams_);
BOTW_EXPORT(0x022254ec, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02225930u>);
BOTW_EXPORT(0x022256a8, &ForkTimer::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0222547c, &constructActionWithPad<ForkTimer, 0x1005aa10u, 0x022258c0u, 0xcu>);

} // namespace uking::action
