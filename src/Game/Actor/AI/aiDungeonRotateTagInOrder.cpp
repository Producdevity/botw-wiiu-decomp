// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDungeonRotateTagInOrder.h"

namespace uking::ai {

bool DungeonRotateTagInOrder::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bb98u, 0x1048bb9cu, 0x100e66d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100e66c8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100e66b8u>>(type);
}

bool DungeonRotateTagInOrder::init_(sead::Heap* heap) { return true; }

void DungeonRotateTagInOrder::leave_() {}

void DungeonRotateTagInOrder::loadParams_() { getStaticParam(&mRotateTurnOn_s, "RotateTurnOn"); }

BOTW_EXPORT(0x0258a828, &DungeonRotateTagInOrder::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0258a8e4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0258a510, &DungeonRotateTagInOrder::init_);
BOTW_EXPORT(0x0258a710, &DungeonRotateTagInOrder::leave_);
BOTW_EXPORT(0x0258a714, &DungeonRotateTagInOrder::loadParams_);

} // namespace uking::ai
