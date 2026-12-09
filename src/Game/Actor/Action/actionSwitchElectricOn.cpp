// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionSwitchElectricOn.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool SwitchElectricOn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab0cu, 0x1048ab10u, 0x100ae264u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100ae254u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100ae244u>>(type);
}

bool SwitchElectricOn::init_(sead::Heap* heap) { return true; }

void SwitchElectricOn::leave_() {}

void SwitchElectricOn::loadParams_() {
    getStaticParam(&mElecReq_s, "ElecReq");
    getStaticParam(&mVolReq_s, "VolReq");
    getStaticParam(&mTargetVol_s, "TargetVol");
    getStaticParam(&mMinEnergyRate_s, "MinEnergyRate");
    getStaticParam(&mUseSklAnm_s, "UseSklAnm");
}

BOTW_EXPORT(0x024152f8, &SwitchElectricOn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024153b4, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02414ec8, &SwitchElectricOn::init_);
BOTW_EXPORT(0x02415140, &SwitchElectricOn::leave_);
BOTW_EXPORT(0x02415144, &SwitchElectricOn::loadParams_);

BOTW_EXPORT(0x02414e34, &constructAction<SwitchElectricOn, 0x100ae2c8u>);

} // namespace uking::action
