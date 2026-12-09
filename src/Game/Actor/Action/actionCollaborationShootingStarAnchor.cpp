// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionCollaborationShootingStarAnchor.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool CollaborationShootingStarAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487ce0u, 0x10487ce4u, 0x1002cc74u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1002cc64u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1002cc54u>>(type);
}

bool CollaborationShootingStarAnchor::init_(sead::Heap* heap) { return true; }

void CollaborationShootingStarAnchor::enter_(ksys::act::ai::InlineParamPack* params) {}

void CollaborationShootingStarAnchor::leave_() {}

void CollaborationShootingStarAnchor::loadParams_() {
    getMapUnitParam(&mCollaboShootingStarStartHour_m, "CollaboShootingStarStartHour");
    getMapUnitParam(&mCollaboShootingStarEndHour_m, "CollaboShootingStarEndHour");
}

void CollaborationShootingStarAnchor::calc_() {}

BOTW_EXPORT(0x021470c0, &CollaborationShootingStarAnchor::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02146f04, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02146f58, &CollaborationShootingStarAnchor::init_);
BOTW_EXPORT(0x02146f60, &CollaborationShootingStarAnchor::enter_);
BOTW_EXPORT(0x02146f68, &CollaborationShootingStarAnchor::leave_);
BOTW_EXPORT(0x02146f6c, &CollaborationShootingStarAnchor::loadParams_);

BOTW_EXPORT(0x02146e94, &constructAction<CollaborationShootingStarAnchor, 0x1002ccc8u>);
BOTW_EXPORT(0x02146f64, &CollaborationShootingStarAnchor::calc_);

} // namespace uking::action
