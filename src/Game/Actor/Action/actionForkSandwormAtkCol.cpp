// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkSandwormAtkCol.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkSandwormAtkCol::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488d48u, 0x10488d4cu, 0x10058508u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100584f8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100584e8u>>(type);
}

bool ForkSandwormAtkCol::init_(sead::Heap* heap) { return true; }

void ForkSandwormAtkCol::loadParams_() {
    getStaticParam(&mMinDamage_s, "MinDamage");
    getStaticParam(&mIsUseTossAt_s, "IsUseTossAt");
    getStaticParam(&mIsColNoHitPlayer_s, "IsColNoHitPlayer");
}

void ForkSandwormAtkCol::calc_() {}

BOTW_EXPORT(0x0221bc50, &ForkSandwormAtkCol::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0221b7ac, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0221b800, &ForkSandwormAtkCol::init_);
BOTW_EXPORT(0x0221b8f4, &ForkSandwormAtkCol::loadParams_);

BOTW_EXPORT(0x0221b720, &constructAction<ForkSandwormAtkCol, 0x10058558u>);
BOTW_EXPORT(0x0221b894, &ForkSandwormAtkCol::calc_);

} // namespace uking::action
