// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionDemoTriggerToggleVisible.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void DemoTriggerToggleVisible::loadParams_() {
    getDynamicParam(&mIsVisible_d, "IsVisible");
    getDynamicParam(&mIsXLinkHandling_d, "IsXLinkHandling");
    getDynamicParam(&mIsClothHandling_d, "IsClothHandling");
}

bool DemoTriggerToggleVisible::init_(sead::Heap* heap) { return true; }

bool DemoTriggerToggleVisible::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10486e78u, 0x10486e7cu, 0x1000c580u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1000c570u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1000c560u>>(type);
}

BOTW_EXPORT(0x02073aac, &DemoTriggerToggleVisible::loadParams_);

BOTW_EXPORT(0x02073834, &constructAction<DemoTriggerToggleVisible, 0x1000c7b4u>);
BOTW_EXPORT(0x020738c0, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02073aa4, &DemoTriggerToggleVisible::init_);
BOTW_EXPORT(0x020747b4, &DemoTriggerToggleVisible::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
