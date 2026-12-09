// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSwitchTorch.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool SwitchTorch::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ddccu, 0x1048ddd0u, 0x10163d88u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10163d78u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10163d68u>>(type);
}

bool SwitchTorch::init_(sead::Heap* heap) { return true; }

void SwitchTorch::leave_() {}

void SwitchTorch::loadParams_() { getMapUnitParam(&mSwitchTorchSpType_m, "SwitchTorchSpType"); }

BOTW_EXPORT(0x02916990, &SwitchTorch::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x029163c8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0291641c, &SwitchTorch::init_);
BOTW_EXPORT(0x02916878, &SwitchTorch::leave_);
BOTW_EXPORT(0x0291687c, &SwitchTorch::loadParams_);

BOTW_EXPORT(0x0291635c, (&constructAiZero<SwitchTorch, kAiCtor, 0x10163e14u>));

} // namespace uking::ai
