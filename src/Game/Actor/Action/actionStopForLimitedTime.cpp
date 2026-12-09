// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStopForLimitedTime.h"

namespace uking::action {

bool StopForLimitedTime::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a9a0u, 0x1048a9a4u, 0x100aa348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100aa338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100aa328u>>(type);
}

bool StopForLimitedTime::init_(sead::Heap* heap) { return true; }

void StopForLimitedTime::leave_() {}

void StopForLimitedTime::loadParams_() {
    getStaticParam(&mKeepActRotation_s, "KeepActRotation");
    getStaticParam(&mEnableStaticCompoundRotate_s, "EnableStaticCompoundRotate");
    getStaticParam(&mIsSetEndByTime_s, "IsSetEndByTime");
    getStaticParam(&mASKeyName_s, "ASKeyName");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

BOTW_EXPORT(0x02400b70, &StopForLimitedTime::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02400c2c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02400100, &StopForLimitedTime::init_);
BOTW_EXPORT(0x024003fc, &StopForLimitedTime::leave_);
BOTW_EXPORT(0x02400400, &StopForLimitedTime::loadParams_);

} // namespace uking::action
