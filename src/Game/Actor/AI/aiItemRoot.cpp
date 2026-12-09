// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiItemRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ItemRoot::loadParams_() {
    getStaticParam(&mAtHitImpulseRate_s, "AtHitImpulseRate");
    getMapUnitParam(&mInitMotionStatus_m, "InitMotionStatus");
}

bool ItemRoot::init_(sead::Heap* heap) { return true; }

void ItemRoot::leave_() {}

bool ItemRoot::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b214u, 0x1048b218u, 0x1011563cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1011562cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1011561cu>>(type);
}

BOTW_EXPORT(0x026dc8d8, &ItemRoot::loadParams_);

BOTW_EXPORT(0x026dc51c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x026dc570, &ItemRoot::init_);
BOTW_EXPORT(0x026dc8d4, &ItemRoot::leave_);
BOTW_EXPORT(0x026dca0c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026dca54, &ItemRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
