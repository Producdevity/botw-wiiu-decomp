// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionEventPlayUiActorName.h"

namespace uking::action {

void EventPlayUiActorName::loadParams_() {
    getDynamicParam(&mClipIndex_d, "ClipIndex");
    getDynamicParam(&mActorType_d, "ActorType");
    getDynamicParam(&mActorName_d, "ActorName");
}

bool EventPlayUiActorName::init_(sead::Heap* heap) { return true; }

bool EventPlayUiActorName::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048841cu, 0x10488420u, 0x1003f994u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1003f984u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1003f974u>>(type);
}

BOTW_EXPORT(0x021aefd4, &EventPlayUiActorName::loadParams_);

BOTW_EXPORT(0x021aea18, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021aea6c, &EventPlayUiActorName::init_);
BOTW_EXPORT(0x021aff28, &EventPlayUiActorName::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
