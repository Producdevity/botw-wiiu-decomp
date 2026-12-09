// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGanonBeastDamageASPlay.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void GanonBeastDamageASPlay::loadParams_() {
    botw::abi::call<void>(0x021eb0e8u, this); // base::loadParams_
    getStaticParam(&mIsStateChange_s, "IsStateChange");
    getAITreeVariable(&mLastDamageWeakPointIdx_a, "LastDamageWeakPointIdx");
}

bool GanonBeastDamageASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488f80u, 0x10488f84u, 0x1005f460u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048888cu, 0x10488890u, 0x1005f450u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005f440u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005f430u>>(type);
}

BOTW_EXPORT(0x0223e68c, &GanonBeastDamageASPlay::loadParams_);

BOTW_EXPORT(0x0223e628, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021eadecu>);
BOTW_EXPORT(0x0223e8b0, &GanonBeastDamageASPlay::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0223e5b8,
            &constructActionWithPad<GanonBeastDamageASPlay, 0x1005f520u, 0x021ead54u, 0x18u>);

} // namespace uking::action
