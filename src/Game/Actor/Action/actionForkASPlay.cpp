// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASPlay.h"

namespace uking::action {

bool ForkASPlay::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488894u, 0x10488898u, 0x1004cdf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048888cu, 0x10488890u, 0x1004cde0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004cdd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004cdc0u>>(type);
}

void ForkASPlay::loadParams_() {
    botw::abi::call<void>(0x021eb0e8u, this);
    getStaticParam(&mASName_s, "ASName");
}

BOTW_EXPORT(0x021eaadc, &ForkASPlay::loadParams_);
BOTW_EXPORT(0x021eaa88, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021eadecu>);
BOTW_EXPORT(0x021eac18, &ForkASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
