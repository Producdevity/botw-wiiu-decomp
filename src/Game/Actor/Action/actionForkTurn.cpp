// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkTurn.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void ForkTurn::loadParams_() {
    getStaticParam(&mRotSpd_s, "RotSpd");
    getStaticParam(&mFinRotate_s, "FinRotate");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mBaseRotRatio_s, "BaseRotRatio");
    getStaticParam(&mRotAccRatio_s, "RotAccRatio");
    getStaticParam(&mRotAccMaxSpeedRatio_s, "RotAccMaxSpeedRatio");
    getStaticParam(&mIsUpdateTarget_s, "IsUpdateTarget");
    getStaticParam(&mIsFollowGround_s, "IsFollowGround");
    getStaticParam(&mIsRotEndFinish_s, "IsRotEndFinish");
    getStaticParam(&mIsFinishForceStopRot_s, "IsFinishForceStopRot");
    getStaticParam(&mIsChangeable_s, "IsChangeable");
    getStaticParam(&mIsUpFollow_s, "IsUpFollow");
}

bool ForkTurn::init_(sead::Heap* heap) { return true; }

bool ForkTurn::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487e58u, 0x10487e5cu, 0x1005b24cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1005b23cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1005b22cu>>(type);
}

void ForkTurn::leave_() {
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mIsFinishForceStopRot_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    botw::abi::tail_call<void>(0x02b746c0u, detail::ptrOf(mActor), 0.0f);
}

BOTW_EXPORT(0x022275ac, &ForkTurn::leave_);
BOTW_EXPORT(0x022275cc, &ForkTurn::loadParams_);

BOTW_EXPORT(0x02226e7c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02226ed0, &ForkTurn::init_);
BOTW_EXPORT(0x02227a4c, &ForkTurn::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
