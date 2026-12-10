// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWarpPLAndResetGimmick.h"

#include "Game/Actor/Action/actionCommon.h"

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

void WarpPLAndResetGimmick::calc_() {
    u32 res_1 = detail::vcallAt<u32>(this, 0xc, 0x2c);
    if (res_1 != 0) {
        return;
    }
    u32 res_2 = detail::vcallAt<u32>(this, 0xc, 0x24);
    if (res_2 != 0) {
        return;
    }
    auto* gval_3 = detail::readGlobalPtr(0x10463ee8u);
    u32 res_4 = botw::abi::call<u32>(0x02c581dcu, gval_3);
    if (res_4 == 0) {
        return;
    }
    detail::setFinished(this);
}

BOTW_EXPORT(0x0244d4d8, &WarpPLAndResetGimmick::calc_);
BOTW_EXPORT(0x0244d554, &WarpPLAndResetGimmick::loadParams_);

BOTW_EXPORT(0x0244d384, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0244d3d8, &WarpPLAndResetGimmick::init_);
BOTW_EXPORT(0x0244d550, &WarpPLAndResetGimmick::leave_);
BOTW_EXPORT(0x0244df4c, &WarpPLAndResetGimmick::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
