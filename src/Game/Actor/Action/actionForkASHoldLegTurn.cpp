// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASHoldLegTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkASHoldLegTurn::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048887cu, 0x10488880u, 0x1004ca9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004ca8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004ca7cu>>(type);
}

bool ForkASHoldLegTurn::init_(sead::Heap* heap) { return true; }

void ForkASHoldLegTurn::loadParams_() {
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mStopSpeedRatio_s, "StopSpeedRatio");
    getStaticParam(&mStopRotSpeedRatio_s, "StopRotSpeedRatio");
    getStaticParam(&mTargetPosNoUpdateArea_s, "TargetPosNoUpdateArea");
    getStaticParam(&mIsFixBoneWithGround_s, "IsFixBoneWithGround");
    getStaticParam(&mRotBaseBoneName_s, "RotBaseBoneName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

void ForkASHoldLegTurn::calc_() { botw::abi::tail_call<void>(0x021e9dd8u, this); }

void ForkASHoldLegTurn::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsFixBoneWithGround_s), 0x0);
    if (val_1 == 0) {
        mFlags.set(Flag_Changeable);
        return;
    }
    void* ptr_3 = detail::readPtr(this, 0x24);
    const u8 gval_4 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_5 = detail::readField<u8>(ptr_3, 0x0);
    if (static_cast<u32>(val_5) == static_cast<u32>(gval_4)) {
        mFlags.set(Flag_Changeable);
        return;
    }
    botw::abi::call<void>(0x02b397a0u, detail::fieldPtr(this, 0x30), &mRotBaseBoneName_s);
    mFlags.set(Flag_Changeable);
}

void ForkASHoldLegTurn::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsFixBoneWithGround_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    void* ptr_2 = detail::readPtr(this, 0x24);
    const u8 gval_3 = detail::readGlobal<u8>(0x10263a00u);
    u8 val_4 = detail::readField<u8>(ptr_2, 0x0);
    if (static_cast<u32>(val_4) == static_cast<u32>(gval_3)) {
        return;
    }
    botw::abi::tail_call<void>(0x02b39830u, detail::fieldPtr(this, 0x30));
}

BOTW_EXPORT(0x021e9c48, &ForkASHoldLegTurn::enter_);
BOTW_EXPORT(0x021e9ed8, &ForkASHoldLegTurn::leave_);
BOTW_EXPORT(0x021e9ed4, &ForkASHoldLegTurn::calc_);
BOTW_EXPORT(0x021ea3f4, &ForkASHoldLegTurn::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021e9c40, &ForkASHoldLegTurn::init_);
BOTW_EXPORT(0x021e9f08, &ForkASHoldLegTurn::loadParams_);

} // namespace uking::action
