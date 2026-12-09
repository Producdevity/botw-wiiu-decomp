// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonMoveTagCont.h"

namespace uking::ai {

bool DungeonMoveTagCont::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb40u, 0x1048bb44u, 0x100e5260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e5250u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e5240u>>(type);
}

bool DungeonMoveTagCont::init_(sead::Heap* heap) { return true; }

void DungeonMoveTagCont::leave_() {}

void DungeonMoveTagCont::loadParams_() {
    getMapUnitParam(&mMoveDis_m, "MoveDis");
    getMapUnitParam(&mReturnDisFromCurrentPos_m, "ReturnDisFromCurrentPos");
    getMapUnitParam(&mReturnSpeedFromCurrentPos_m, "ReturnSpeedFromCurrentPos");
}

BOTW_EXPORT(0x025843e0, &DungeonMoveTagCont::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02583c90, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02583ce4, &DungeonMoveTagCont::init_);
BOTW_EXPORT(0x02584168, &DungeonMoveTagCont::leave_);
BOTW_EXPORT(0x0258416c, &DungeonMoveTagCont::loadParams_);

} // namespace uking::ai
