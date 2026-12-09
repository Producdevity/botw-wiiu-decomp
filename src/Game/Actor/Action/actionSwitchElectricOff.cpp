// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchElectricOff.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SwitchElectricOff::loadParams_() {
    getStaticParam(&mVolReq_s, "VolReq");
    getStaticParam(&mTargetVol_s, "TargetVol");
    getStaticParam(&mUseSklAnm_s, "UseSklAnm");
}

bool SwitchElectricOff::init_(sead::Heap* heap) { return true; }

void SwitchElectricOff::leave_() {}

bool SwitchElectricOff::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab04u, 0x1048ab08u, 0x100ae0e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ae0d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ae0c8u>>(type);
}

BOTW_EXPORT(0x02414bb0, &SwitchElectricOff::loadParams_);

BOTW_EXPORT(0x02414920, &constructAction<SwitchElectricOff, 0x100ae134u>);
BOTW_EXPORT(0x024149ac, &SwitchElectricOff::init_);
BOTW_EXPORT(0x02414bac, &SwitchElectricOff::leave_);
BOTW_EXPORT(0x02414d24, &SwitchElectricOff::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02414de0, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
