// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLynelAttackASPlay.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void LynelAttackASPlay::loadParams_() {
    getStaticParam(&mWeaponIdx_s, "WeaponIdx");
    getStaticParam(&mEndState_s, "EndState");
    getStaticParam(&mChangeableTiming_s, "ChangeableTiming");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mSpeed_s, "Speed");
    getStaticParam(&mTransAccRatio_s, "TransAccRatio");
    getStaticParam(&mRotAccRatio_s, "RotAccRatio");
    getStaticParam(&mRange_s, "Range");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
    getStaticParam(&mJumpUpSpeedReduceRatio_s, "JumpUpSpeedReduceRatio");
    getStaticParam(&mIsIgnoreSame_s, "IsIgnoreSame");
    getStaticParam(&mUseAnimeDriven_s, "UseAnimeDriven");
    getStaticParam(&mIsCheckNavMesh_s, "IsCheckNavMesh");
    getStaticParam(&mASName_s, "ASName");
    getDynamicParam(&mTargetPos_d, "TargetPos");
}

bool LynelAttackASPlay::init_(sead::Heap* heap) { return true; }

bool LynelAttackASPlay::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104899e0u, 0x104899dcu, 0x1007a958u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1007a948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1007a938u>>(type);
}

void LynelAttackASPlay::leave_() {
    botw::abi::tail_call<void>(0x02b39830u, detail::fieldPtr(this, 0x54));
}

BOTW_EXPORT(0x022eb7f0, &LynelAttackASPlay::leave_);
BOTW_EXPORT(0x022eb7f8, &LynelAttackASPlay::loadParams_);

BOTW_EXPORT(0x022e9c10, &LynelAttackASPlay::init_);
BOTW_EXPORT(0x022ebe04, &LynelAttackASPlay::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
