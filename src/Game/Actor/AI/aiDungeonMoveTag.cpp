// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonMoveTag.h"

namespace uking::ai {

bool DungeonMoveTag::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb38u, 0x1048bb3cu, 0x100e50d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e50c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e50b8u>>(type);
}

bool DungeonMoveTag::init_(sead::Heap* heap) { return true; }

void DungeonMoveTag::leave_() {}

void DungeonMoveTag::loadParams_() {
    getMapUnitParam(&mInitDgnMoveDis_m, "InitDgnMoveDis");
    getMapUnitParam(&mMoveDis_m, "MoveDis");
}

BOTW_EXPORT(0x02583aec, &DungeonMoveTag::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02583ba8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02583570, &DungeonMoveTag::init_);
BOTW_EXPORT(0x02583894, &DungeonMoveTag::leave_);
BOTW_EXPORT(0x02583898, &DungeonMoveTag::loadParams_);

} // namespace uking::ai
