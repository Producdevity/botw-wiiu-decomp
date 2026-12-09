// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGameDataFlagSelector.h"

namespace uking::ai {

bool GameDataFlagSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c09cu, 0x1048c0a0u, 0x100fb328u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fb318u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fb308u>>(type);
}

bool GameDataFlagSelector::init_(sead::Heap* heap) { return true; }

void GameDataFlagSelector::leave_() {}

void GameDataFlagSelector::loadParams_() {
    getStaticParam(&mCheckOnEnterOnly_s, "CheckOnEnterOnly");
    getMapUnitParam(&mClearFlag_m, "ClearFlag");
}

BOTW_EXPORT(0x0262c15c, &GameDataFlagSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0262bf1c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0262bf70, &GameDataFlagSelector::init_);
BOTW_EXPORT(0x0262c010, &GameDataFlagSelector::leave_);
BOTW_EXPORT(0x0262c014, &GameDataFlagSelector::loadParams_);

} // namespace uking::ai
