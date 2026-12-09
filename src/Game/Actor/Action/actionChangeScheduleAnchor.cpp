// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionChangeScheduleAnchor.h"

namespace uking::action {

void ChangeScheduleAnchor::loadParams_() {
    getDynamicParam(&mScheduleName_d, "ScheduleName");
    getDynamicParam(&mAnchorUniqueName_d, "AnchorUniqueName");
}

bool ChangeScheduleAnchor::init_(sead::Heap* heap) { return true; }

bool ChangeScheduleAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487c04u, 0x10487c08u, 0x1002ab28u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002ab18u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002ab08u>>(type);
}

BOTW_EXPORT(0x0213c3e0, &ChangeScheduleAnchor::loadParams_);

BOTW_EXPORT(0x0213c158, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0213c3d8, &ChangeScheduleAnchor::init_);
BOTW_EXPORT(0x0213cae8, &ChangeScheduleAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
