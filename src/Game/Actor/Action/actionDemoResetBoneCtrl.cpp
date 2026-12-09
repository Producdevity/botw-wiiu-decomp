// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoResetBoneCtrl.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool DemoResetBoneCtrl::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fd00u, 0x104925d4u, 0x102813f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102813e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102813d0u>>(type);
}

bool DemoResetBoneCtrl::init_(sead::Heap* heap) { return true; }

void DemoResetBoneCtrl::loadParams_() { getDynamicParam(&mResetTarget_d, "ResetTarget"); }

BOTW_EXPORT(0x031133c0, &DemoResetBoneCtrl::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x03112e24, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x03112f14, &DemoResetBoneCtrl::init_);
BOTW_EXPORT(0x03112f1c, &DemoResetBoneCtrl::loadParams_);

BOTW_EXPORT(0x03112db8, &constructAction<DemoResetBoneCtrl, 0x10281428u>);

} // namespace uking::action
