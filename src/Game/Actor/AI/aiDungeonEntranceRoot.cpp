// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonEntranceRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool DungeonEntranceRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb30u, 0x1048bb34u, 0x100e4f20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e4f10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e4f00u>>(type);
}

bool DungeonEntranceRoot::init_(sead::Heap* heap) { return true; }

void DungeonEntranceRoot::leave_() {}

void DungeonEntranceRoot::loadParams_() { getStaticParam(&mIsCheckClear_s, "IsCheckClear"); }

BOTW_EXPORT(0x0258343c, &DungeonEntranceRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02582e78, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02582ecc, &DungeonEntranceRoot::init_);
BOTW_EXPORT(0x02583150, &DungeonEntranceRoot::leave_);
BOTW_EXPORT(0x02583154, &DungeonEntranceRoot::loadParams_);

BOTW_EXPORT(0x02582e0c, (&constructAiZero<DungeonEntranceRoot, kAiCtor, 0x100e4fa8u>));

} // namespace uking::ai
