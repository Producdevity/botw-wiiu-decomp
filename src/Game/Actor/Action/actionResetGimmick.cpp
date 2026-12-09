// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionResetGimmick.h"

namespace uking::action {

void ResetGimmick::loadParams_() {
    getDynamicParam(&mSystemResetOption_d, "SystemResetOption");
    getDynamicParam(&mIsResetCamera_d, "IsResetCamera");
    getDynamicParam(&mAdditionalResetActor_d, "AdditionalResetActor");
}

bool ResetGimmick::init_(sead::Heap* heap) { return true; }

void ResetGimmick::leave_() {}

bool ResetGimmick::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a310u, 0x1048a314u, 0x10095784u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10095774u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10095764u>>(type);
}

BOTW_EXPORT(0x02387340, &ResetGimmick::loadParams_);

BOTW_EXPORT(0x023871f8, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0238724c, &ResetGimmick::init_);
BOTW_EXPORT(0x0238733c, &ResetGimmick::leave_);
BOTW_EXPORT(0x02387f08, &ResetGimmick::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
