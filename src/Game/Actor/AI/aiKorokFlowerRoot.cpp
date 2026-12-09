// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiKorokFlowerRoot.h"

namespace uking::ai {

bool KorokFlowerRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c7ecu, 0x1048c7f0u, 0x10117ff8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10117fe8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10117fd8u>>(type);
}

bool KorokFlowerRoot::init_(sead::Heap* heap) { return true; }

void KorokFlowerRoot::leave_() {}

void KorokFlowerRoot::loadParams_() {
    getMapUnitParam(&mIsNoAppearEffect_m, "IsNoAppearEffect");
    getMapUnitParam(&mIsLastKorokFlower_m, "IsLastKorokFlower");
}

BOTW_EXPORT(0x026ea8c8, &KorokFlowerRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x026ea530, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026ea584, &KorokFlowerRoot::init_);
BOTW_EXPORT(0x026ea77c, &KorokFlowerRoot::leave_);
BOTW_EXPORT(0x026ea780, &KorokFlowerRoot::loadParams_);

} // namespace uking::ai
