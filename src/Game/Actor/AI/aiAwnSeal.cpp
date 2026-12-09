// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAwnSeal.h"

namespace uking::ai {

void AwnSeal::loadParams_() {
    botw::abi::call<void>(0x025c6c6cu, this); // uking::ai::EnemyNormal::loadParams_
    getStaticParam(&mSealedSight_s, "SealedSight");
    getStaticParam(&mSealedHearing_s, "SealedHearing");
    getStaticParam(&mSealedTerror_s, "SealedTerror");
    getStaticParam(&mSealedWorry_s, "SealedWorry");
}

bool AwnSeal::init_(sead::Heap* heap) { return botw::abi::call<bool>(0x025c2384u, this, heap); }

bool AwnSeal::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b558u, 0x1048b55cu, 0x100d256cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b490u, 0x1048b494u, 0x100d255cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100d254cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100d253cu>>(type);
}

BOTW_EXPORT(0x02507e5c, &AwnSeal::loadParams_);

BOTW_EXPORT(0x02507b20, &ksys::act::ai::ActionBase::destroyBaseDefault<0x025c21d0u>);
BOTW_EXPORT(0x02507b74, &AwnSeal::init_);
BOTW_EXPORT(0x02508008, &AwnSeal::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
