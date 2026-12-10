// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkFlyToTargetDirect.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkFlyToTargetDirect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488ab8u, 0x10488ab4u, 0x10052604u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487920u, 0x1048791cu, 0x100525f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100525e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100525d4u>>(type);
}

bool ForkFlyToTargetDirect::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02231744u, this, heap);
}

void ForkFlyToTargetDirect::loadParams_() {
    botw::abi::call<void>(0x02231768u, this); // base::loadParams_
    getStaticParam(&mFinRadius_s, "FinRadius");
    getStaticParam(&mMoveSpd_s, "MoveSpd");
    getDynamicParam(&mTargetPos_d, "TargetPos");
    getStaticParam(&mOnEndForceStop_s, "OnEndForceStop");
    getStaticParam(&mOnGround_s, "OnGround");
}

void ForkFlyToTargetDirect::leave_() {
    botw::abi::call<void>(0x0223175cu, this);
    u8 val_1 = detail::readField<u8>(detail::ptrOf(mOnEndForceStop_s), 0x0);
    if (val_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0339e0c0u, detail::ptrOf(mActor), detail::globalPtr(0x10549dd0u));
}

BOTW_EXPORT(0x02204b84, &ForkFlyToTargetDirect::leave_);
BOTW_EXPORT(0x0220508c, &ForkFlyToTargetDirect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022047f8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x022316e4u>);
BOTW_EXPORT(0x0220484c, &ForkFlyToTargetDirect::init_);
BOTW_EXPORT(0x02204bd0, &ForkFlyToTargetDirect::loadParams_);

} // namespace uking::action
