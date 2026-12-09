#include "Game/Actor/AI/aiGanonReaction.h"

namespace uking::ai {

bool GanonReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c160u, 0x1048c164u, 0x100fe7d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1d4u, 0x1048b1d8u, 0x100fe774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fe764u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fe754u>>(type);
}

void GanonReaction::loadParams_() { botw::abi::call<void>(0x025a1c34u, this); }

BOTW_EXPORT(0x026449bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02645234, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02645270, &aiPostLeave);
BOTW_EXPORT(0x0264527c, &GanonReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02644f80, &GanonReaction::loadParams_);

} // namespace uking::ai
