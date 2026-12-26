// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBalloonRopeBase.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void BalloonRopeBase::loadParams_() {
    botw::abi::call<void>(0x02102ec4u, this); // uking::action::BalloonBase::loadParams_
    getStaticParam(&mConnectReleaseTimer_s, "ConnectReleaseTimer");
    getStaticParam(&mClampWindForceScale_s, "ClampWindForceScale");
    getStaticParam(&mReduceVel_s, "ReduceVel");
    getDynamicParam(&mConnectRigidName_d, "ConnectRigidName");
    getDynamicParam(&mConnectRigidOffset_d, "ConnectRigidOffset");
    getDynamicParam(&mRopeActorHandle_d, "RopeActorHandle");
}

bool BalloonRopeBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487868u, 0x10487864u, 0x100216e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048784cu, 0x10487850u, 0x100216d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100216b8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100216a8u>>(type);
}

bool BalloonRopeBase::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021019fcu, this, heap);
}

void BalloonRopeBase::leave_() {
    botw::abi::call<void>(0x02102d60u, this);
    botw::abi::call<void>(0x0210340cu, this, 1.0f);
    u32 res_1 = botw::abi::call<u32>(0x0378af4cu, detail::ptrOf(mActor));
    if (res_1 == 0) {
        return;
    }
    botw::abi::call<void>(0x0378b19cu, detail::ptrOf(mActor), 0x0u);
}

BOTW_EXPORT(0x02103f08, &BalloonRopeBase::leave_);
BOTW_EXPORT(0x02103bc8, &BalloonRopeBase::init_);
BOTW_EXPORT(0x02103f64, &BalloonRopeBase::loadParams_);

BOTW_EXPORT(0x02103b74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0210187cu>);
BOTW_EXPORT(0x02104b70, &BalloonRopeBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
