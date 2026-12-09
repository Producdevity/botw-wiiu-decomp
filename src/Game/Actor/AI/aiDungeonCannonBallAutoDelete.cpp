// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonCannonBallAutoDelete.h"

namespace uking::ai {

bool DungeonCannonBallAutoDelete::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb28u, 0x1048bb2cu, 0x100e4d80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e4d70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e4d60u>>(type);
}

bool DungeonCannonBallAutoDelete::init_(sead::Heap* heap) { return true; }

void DungeonCannonBallAutoDelete::leave_() {}

void DungeonCannonBallAutoDelete::loadParams_() {
    getStaticParam(&mTriggerVelocityKeepTime_s, "TriggerVelocityKeepTime");
    getStaticParam(&mTriggerVelocity_s, "TriggerVelocity");
}

BOTW_EXPORT(0x02582d50, &DungeonCannonBallAutoDelete::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02582a68, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02582abc, &DungeonCannonBallAutoDelete::init_);
BOTW_EXPORT(0x02582be4, &DungeonCannonBallAutoDelete::leave_);
BOTW_EXPORT(0x02582be8, &DungeonCannonBallAutoDelete::loadParams_);

} // namespace uking::ai
