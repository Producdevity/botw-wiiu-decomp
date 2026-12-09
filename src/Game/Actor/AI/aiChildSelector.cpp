// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiChildSelector.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void ChildSelector::loadParams_() {
    getStaticParam(&mIsNoChildForceEnd_s, "IsNoChildForceEnd");
    getStaticParam(&mIsCheckEveryFrame_s, "IsCheckEveryFrame");
}

bool ChildSelector::init_(sead::Heap* heap) { return true; }

void ChildSelector::leave_() {}

bool ChildSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b7d4u, 0x1048b7d8u, 0x100da424u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100da414u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100da404u>>(type);
}

bool ChildSelector::isFinished() const { return forwardChildBool<0x2cu>(this); }

BOTW_EXPORT(0x02541120, &ChildSelector::loadParams_);

BOTW_EXPORT(0x02540e7c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02540ed0, &ChildSelector::init_);
BOTW_EXPORT(0x0254111c, &ChildSelector::leave_);
BOTW_EXPORT(0x02541250, &ChildSelector::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02541314, &ChildSelector::isFinished);

BOTW_EXPORT(0x02540e0c, (&constructAiZero<ChildSelector, kAiCtor, 0x100da49cu>));

} // namespace uking::ai
