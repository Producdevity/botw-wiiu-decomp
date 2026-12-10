// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGuardianStopWait.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool GuardianStopWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489368u, 0x10489364u, 0x1006a068u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048926cu, 0x10489270u, 0x1006a058u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1006a048u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1006a038u>>(type);
}

bool GuardianStopWait::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0226c884u, this, heap);
}

void GuardianStopWait::loadParams_() {
    botw::abi::call<void>(0x0226ca64u, this);
    getStaticParam(&mSpeed_s, "Speed");
    getDynamicParam(&mDynStopTime_d, "DynStopTime");
    getDynamicParam(&mDynStopPos_d, "DynStopPos");
}

void GuardianStopWait::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0226c9f4u, this);
    u32 res_1 = botw::abi::call<u32>(0x0226cb04u, this);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x020411fcu, res_1, 1u);
}

void GuardianStopWait::calc_() {
    botw::abi::call<void>(0x0226ca30u, this);
    u32 res_1 = botw::abi::call<u32>(0x0226cb04u, this);
    if (res_1 == 0) {
        detail::setFailed(this);
        return;
    }
    f32 fval_2 = detail::readField<f32>(detail::globalPtr(res_1), 0xea0);
    f32 fval_3 = detail::readField<f32>(detail::ptrOf(mDynStopTime_d), 0x0);
    if (fval_3 > fval_2) {
        return;
    }
    detail::setFinished(this);
}

void GuardianStopWait::leave_() {
    botw::abi::call<void>(0x0226ca34u, this);
    u32 res_1 = botw::abi::call<u32>(0x0226cb04u, this);
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x020411fcu, res_1, 0u);
}

BOTW_EXPORT(0x0227862c, &GuardianStopWait::enter_);
BOTW_EXPORT(0x02278670, &GuardianStopWait::calc_);
BOTW_EXPORT(0x022786e4, &GuardianStopWait::leave_);
BOTW_EXPORT(0x02278728, &GuardianStopWait::loadParams_);
BOTW_EXPORT(0x02278628, &GuardianStopWait::init_);
BOTW_EXPORT(0x02279030, &GuardianStopWait::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
