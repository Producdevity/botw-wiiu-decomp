// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWaterDivingJump.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerWaterDivingJump::loadParams_() {
    getStaticParam(&mDiveSpeedF_s, "DiveSpeedF");
    getStaticParam(&mDiveHeight_s, "DiveHeight");
    getStaticParam(&mDiveSpeedDec_s, "DiveSpeedDec");
}

bool PlayerWaterDivingJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900c8u, 0x1049116cu, 0x101dd4c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd4b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd4a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd490u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd480u>>(type);
}

bool PlayerWaterDivingJump::isChangeable() const { return true; }

bool PlayerWaterDivingJump::isFinished() const {
    return botw::abi::tail_call<bool>(0x02d82148u, detail::ptrOf(mActor));
}

void PlayerWaterDivingJump::leave_() {
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mActor), 0x12b8);
    botw::abi::call<void>(0x0344e908u, res_1, fval_2);
}

BOTW_EXPORT(0x02cf844c, &PlayerWaterDivingJump::isFinished);
BOTW_EXPORT(0x02cf87c4, &PlayerWaterDivingJump::leave_);
BOTW_EXPORT(0x02cf8808, &PlayerWaterDivingJump::loadParams_);

BOTW_EXPORT(0x02cf8b54, &PlayerWaterDivingJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cf8c94, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cf8ce8, &PlayerWaterDivingJump::isChangeable);

} // namespace uking::action
