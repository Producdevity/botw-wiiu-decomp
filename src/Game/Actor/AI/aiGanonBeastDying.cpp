#include "Game/Actor/AI/aiGanonBeastDying.h"

namespace uking::ai {

bool GanonBeastDying::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0263afa0u, this, heap);
}

void GanonBeastDying::leave_() { botw::abi::call<void>(0x0263b3f4u, this); }

bool GanonBeastDying::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0ecu, 0x1048c0f0u, 0x100fc598u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c0e4u, 0x1048c0e8u, 0x100fc588u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fc578u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fc568u>>(type);
}

void GanonBeastDying::loadParams_() { botw::abi::call<void>(0x0263b438u, this); }

BOTW_EXPORT(0x026367e8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0263af4cu>);
BOTW_EXPORT(0x0263683c, &GanonBeastDying::init_);
BOTW_EXPORT(0x026368f8, &GanonBeastDying::leave_);
BOTW_EXPORT(0x0263698c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026369c8, &aiPostLeave);
BOTW_EXPORT(0x026369d4, &GanonBeastDying::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02636784, (&constructAiZero<GanonBeastDying, 0x0263aed8u, 0x100fc5b8u, 0x0u>));
BOTW_EXPORT(0x026368fc, &GanonBeastDying::loadParams_);

} // namespace uking::ai
