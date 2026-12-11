// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/System/Action/actionSystemSetWindAction.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void SystemSetWindAction::loadParams_() {
    getDynamicParam(&mWindDirX_d, "WindDirX");
    getDynamicParam(&mWindDirY_d, "WindDirY");
    getDynamicParam(&mWindDirZ_d, "WindDirZ");
    getDynamicParam(&mWindPower_d, "WindPower");
    getDynamicParam(&mIsAutoWind_d, "IsAutoWind");
}

bool SystemSetWindAction::init_(sead::Heap* heap) { return true; }

void SystemSetWindAction::enter_(ksys::act::ai::InlineParamPack* params) {}

bool SystemSetWindAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490134u, 0x10493a0cu, 0x102b8344u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102b8334u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102b8324u>>(type);
}

void SystemSetWindAction::calc_() {
    void* windMgr = detail::readGlobalPtr(0x1047be88u);
    if (!windMgr) {
        return;
    }
    botw::GuestLocal<sead::Vector3f> dir;
    dir->x = *mWindDirX_d;
    dir->y = *mWindDirY_d;
    dir->z = *mWindDirZ_d;
    botw::abi::call<void>(0x036792ecu, windMgr, dir.ptr(), 0u, static_cast<f32>(*mWindPower_d));
}

void SystemSetWindAction::leave_() {
    auto* gval_1 = detail::readGlobalPtr(0x1047be88u);
    botw::abi::tail_call<void>(0x03679320u, gval_1);
}

BOTW_EXPORT(0x0338e93c, &SystemSetWindAction::calc_);
BOTW_EXPORT(0x0338e9bc, &SystemSetWindAction::leave_);
BOTW_EXPORT(0x0338e9c8, &SystemSetWindAction::loadParams_);

BOTW_EXPORT(0x0338e898, &constructAction<SystemSetWindAction, 0x102b8390u>);
BOTW_EXPORT(0x0338e930, &SystemSetWindAction::init_);
BOTW_EXPORT(0x0338e938, &SystemSetWindAction::enter_);
BOTW_EXPORT(0x0338f3b8, &SystemSetWindAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0338f474, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
