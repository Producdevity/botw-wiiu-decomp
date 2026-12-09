// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPLAndResetGimmick.h"

namespace uking::action {

void WarpPLAndResetGimmick::loadParams_() {
    getDynamicParam(&mSystemResetOption_d, "SystemResetOption");
    getDynamicParam(&mStartPosName_d, "StartPosName");
    getDynamicParam(&mAdditionalResetActor_d, "AdditionalResetActor");
}

bool WarpPLAndResetGimmick::init_(sead::Heap* heap) { return true; }

void WarpPLAndResetGimmick::leave_() {}

bool WarpPLAndResetGimmick::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ae94u, 0x1048ae98u, 0x100b8c0cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100b8bfcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100b8becu>>(type);
}

BOTW_EXPORT(0x0244d554, &WarpPLAndResetGimmick::loadParams_);

BOTW_EXPORT(0x0244d384, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244d3d8, &WarpPLAndResetGimmick::init_);
BOTW_EXPORT(0x0244d550, &WarpPLAndResetGimmick::leave_);
BOTW_EXPORT(0x0244df4c, &WarpPLAndResetGimmick::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
