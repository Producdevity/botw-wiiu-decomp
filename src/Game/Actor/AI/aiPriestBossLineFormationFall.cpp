// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiPriestBossLineFormationFall.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void PriestBossLineFormationFall::loadParams_() {
    botw::abi::call<void>(0x0281bfc0u, this); // base::loadParams_
    getStaticParam(&mWarpHightOffset_s, "WarpHightOffset");
}

bool PriestBossLineFormationFall::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x0281b804u, this, heap);
}

void PriestBossLineFormationFall::leave_() { botw::abi::call<void>(0x0281bdccu, this); }

bool PriestBossLineFormationFall::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d420u, 0x1048d424u, 0x10140268u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d2f8u, 0x1048d2fcu, 0x101401e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101401d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101401c0u>>(type);
}

BOTW_EXPORT(0x0282c464, &PriestBossLineFormationFall::loadParams_);

BOTW_EXPORT(0x0282be3c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0281b7a8u>);
BOTW_EXPORT(0x0282be90, &PriestBossLineFormationFall::init_);
BOTW_EXPORT(0x0282c460, &PriestBossLineFormationFall::leave_);
BOTW_EXPORT(0x0282ce5c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282ceac, &PriestBossLineFormationFall::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
