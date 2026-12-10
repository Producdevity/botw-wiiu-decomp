// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerWaterFallJump.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerWaterFallJump::loadParams_() {
    getStaticParam(&mJumpSpeedF_s, "JumpSpeedF");
    getStaticParam(&mJumpHeight_s, "JumpHeight");
    getStaticParam(&mJumpHeightWaterRemain_s, "JumpHeightWaterRemain");
    getStaticParam(&mJumpHeightWithZora_s, "JumpHeightWithZora");
}

bool PlayerWaterFallJump::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104900d0u, 0x10491174u, 0x101dd820u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101dd810u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101dd800u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101dd7f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101dd7e0u>>(type);
}

bool PlayerWaterFallJump::isChangeable() const { return false; }

void PlayerWaterFallJump::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x02c64378u, this);
    u32 val_1 = detail::readField<u32>(detail::ptrOf(mActor), 0x8dc);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8dc, static_cast<u32>((val_1 | 2u)));
    u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x8e0);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x8e0, static_cast<u32>((val_2 | 0x8000u)));
    botw::abi::call<void>(0x02d4ad40u, detail::ptrOf(mActor), detail::globalPtr(0x101dd834u), 1u,
                          -1.0f);
    u32 res_3 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_3 == 0) {
        f32 fval_4 = detail::readField<f32>(detail::ptrOf(mJumpSpeedF_s), 0x0);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, fval_4);
        f32 fval_5 = detail::readField<f32>(detail::ptrOf(mJumpSpeedF_s), 0x0);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, fval_5);
        return;
    }
    botw::abi::call<void>(0x0344a3e8u, res_3, 1u);
    u32 res_6 = botw::abi::call<u32>(0x02e1af3cu, nullptr);
    if (res_6 == 0) {
        f32 fval_7 = detail::readField<f32>(detail::ptrOf(mJumpHeight_s), 0x0);
        botw::abi::call<void>(0x0344e840u, res_3, fval_7);
        f32 fval_8 = detail::readField<f32>(detail::ptrOf(mJumpSpeedF_s), 0x0);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, fval_8);
        f32 fval_9 = detail::readField<f32>(detail::ptrOf(mJumpSpeedF_s), 0x0);
        detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, fval_9);
        return;
    } else {
        u32 val_10 = detail::readField<u32>(detail::ptrOf(mActor), 0x844);
        if ((val_10 & 0x1000000u) == 0u) {
            f32 fval_11 = detail::readField<f32>(detail::ptrOf(mJumpHeightWaterRemain_s), 0x0);
            botw::abi::call<void>(0x0344e840u, res_3, fval_11);
            f32 fval_12 = detail::readField<f32>(detail::ptrOf(mJumpSpeedF_s), 0x0);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, fval_12);
            f32 fval_13 = detail::readField<f32>(detail::ptrOf(mJumpSpeedF_s), 0x0);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, fval_13);
            return;
        } else {
            f32 fval_14 = detail::readField<f32>(detail::ptrOf(mJumpHeightWithZora_s), 0x0);
            botw::abi::call<void>(0x0344e840u, res_3, fval_14);
            f32 fval_15 = detail::readField<f32>(detail::ptrOf(mJumpSpeedF_s), 0x0);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae4, fval_15);
            f32 fval_16 = detail::readField<f32>(detail::ptrOf(mJumpSpeedF_s), 0x0);
            detail::writeField<f32>(detail::ptrOf(mActor), 0x1ae8, fval_16);
            return;
        }
    }
}

void PlayerWaterFallJump::calc_() {
    botw::abi::call<void>(0x02d6b514u, detail::ptrOf(mActor));
    f32 fval_1 = detail::readField<f32>(detail::ptrOf(mActor), 0x260);
    if (fval_1 > 0.00999999978f) {
        return;
    }
    detail::setFinished(this);
}

void PlayerWaterFallJump::leave_() {
    botw::abi::tail_call<void>(0x02d85874u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02cf9e54, &PlayerWaterFallJump::enter_);
BOTW_EXPORT(0x02cf9f54, &PlayerWaterFallJump::calc_);
BOTW_EXPORT(0x02cf9fa4, &PlayerWaterFallJump::leave_);
BOTW_EXPORT(0x02cf9fac, &PlayerWaterFallJump::loadParams_);

BOTW_EXPORT(0x02cfa324, &PlayerWaterFallJump::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02cfa464, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02cfa4b8, &PlayerWaterFallJump::isChangeable);

} // namespace uking::action
