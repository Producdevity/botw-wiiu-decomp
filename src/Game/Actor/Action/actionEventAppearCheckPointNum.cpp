// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventAppearCheckPointNum.h"

namespace uking::action {

void EventAppearCheckPointNum::loadParams_() {
    getDynamicParam(&mIconType_d, "IconType");
    getDynamicParam(&mGameDataIntTargetCounter_d, "GameDataIntTargetCounter");
}

bool EventAppearCheckPointNum::init_(sead::Heap* heap) { return true; }

bool EventAppearCheckPointNum::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104882c4u, 0x104882c8u, 0x1003bc44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003bc34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003bc24u>>(type);
}

BOTW_EXPORT(0x02197cb0, &EventAppearCheckPointNum::loadParams_);

BOTW_EXPORT(0x02197c20, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02197ca8, &EventAppearCheckPointNum::init_);
BOTW_EXPORT(0x02198578, &EventAppearCheckPointNum::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
