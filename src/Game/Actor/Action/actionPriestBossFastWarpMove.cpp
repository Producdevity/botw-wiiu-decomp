// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPriestBossFastWarpMove.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool PriestBossFastWarpMove::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a150u, 0x1048a14cu, 0x1008ffecu>,
        sead::RuntimeTypeInfo::TypeNode<0x10487144u, 0x10487148u, 0x1008ffdcu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008ffccu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008ffbcu>>(type);
}

bool PriestBossFastWarpMove::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023630d4u, this, heap);
}

void PriestBossFastWarpMove::loadParams_() {
    botw::abi::call<void>(0x023630e8u, this);
    getStaticParam(&mAfterImage0AppearFrame_s, "AfterImage0AppearFrame");
    getStaticParam(&mAfterImage1AppearFrame_s, "AfterImage1AppearFrame");
    getStaticParam(&mAppearFrame_s, "AppearFrame");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mCurrentFrame_d, "CurrentFrame");
    getDynamicParam(&mIsCloseMove_d, "IsCloseMove");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getDynamicParam(&mMoveDstPos_d, "MoveDstPos");
    getDynamicParam(&mAfterImage0Pos_d, "AfterImage0Pos");
    getDynamicParam(&mAfterImage1Pos_d, "AfterImage1Pos");
}

bool PriestBossFastWarpMove::isFinished() const {
    f32 fval_1 = detail::readField<f32>(this, 0x14c);
    f32 fval_2 = detail::readField<f32>(detail::ptrOf(mAppearFrame_s), 0x0);
    if (!(fval_1 < fval_2)) {
        return true;
    }
    u8 val_3 = detail::readField<u8>(this, 0xb);
    return ((val_3 & 1u)) != 0;
}

void PriestBossFastWarpMove::leave_() {
    botw::abi::call<void>(0x023630e4u, this);
    u32 res_1 = botw::abi::call<u32>(0x037966a8u, detail::ptrOf(mActor));
    if (res_1 == 0) {
        u32 val_2 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
        detail::writeField<u32>(detail::ptrOf(mActor), 0x364,
                                static_cast<u32>((val_2 & 0xffffffdfu)));
        return;
    }
    botw::abi::call<void>(0x0344bafcu, res_1);
    botw::abi::call<void>(0x03448a68u, res_1, 1u);
    botw::abi::call<void>(0x0344e9e0u, res_1, 1u);
    u32 val_3 = detail::readField<u32>(detail::ptrOf(mActor), 0x364);
    detail::writeField<u32>(detail::ptrOf(mActor), 0x364, static_cast<u32>((val_3 & 0xffffffdfu)));
}

BOTW_EXPORT(0x023642c8, &PriestBossFastWarpMove::isFinished);
BOTW_EXPORT(0x02364dc4, &PriestBossFastWarpMove::leave_);
BOTW_EXPORT(0x02364e3c, &PriestBossFastWarpMove::loadParams_);
BOTW_EXPORT(0x02364528, &PriestBossFastWarpMove::init_);
BOTW_EXPORT(0x02365ddc, &PriestBossFastWarpMove::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
