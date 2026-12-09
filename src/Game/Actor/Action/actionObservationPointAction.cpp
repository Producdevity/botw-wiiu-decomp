// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionObservationPointAction.h"

namespace uking::action {

bool ObservationPointAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fe34u, 0x1049292cu, 0x1029b270u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1029b260u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1029b250u>>(type);
}

void ObservationPointAction::enter_(ksys::act::ai::InlineParamPack* params) {}

void ObservationPointAction::leave_() {}

void ObservationPointAction::loadParams_() { getMapUnitParam(&mPointName_m, "PointName"); }

void ObservationPointAction::calc_() {}

BOTW_EXPORT(0x0326ad68, &ObservationPointAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0326ae30, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0326ae24, &ObservationPointAction::enter_);
BOTW_EXPORT(0x0326ae2c, &ObservationPointAction::leave_);
BOTW_EXPORT(0x0326ac80, &ObservationPointAction::loadParams_);

BOTW_EXPORT(0x0326ae28, &ObservationPointAction::calc_);

} // namespace uking::action
