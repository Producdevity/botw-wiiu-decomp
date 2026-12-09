// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiHorse.h"

namespace uking::ai {

bool Horse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c5a4u, 0x1048c5a8u, 0x1010efe0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1010ef68u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1010ef58u>>(type);
}

void Horse::leave_() { botw::abi::tail_call<void>(0x026b0284u, this); }

void Horse::loadParams_() {
    getStaticParam(&mDistanceFall_s, "DistanceFall");
    getStaticParam(&mDistanceFallDie_s, "DistanceFallDie");
}

BOTW_EXPORT(0x026b2cd8, &Horse::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026b2d94, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026b1fbc, &Horse::leave_);
BOTW_EXPORT(0x026b2640, &Horse::loadParams_);

} // namespace uking::ai
