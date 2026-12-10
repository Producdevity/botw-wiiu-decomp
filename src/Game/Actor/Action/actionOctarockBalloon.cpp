// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionOctarockBalloon.h"

namespace uking::action {

void OctarockBalloon::loadParams_() {
    botw::abi::call<void>(0x02103f64u, this); // uking::action::BalloonRopeBase::loadParams_
    getStaticParam(&mTargetScale_s, "TargetScale");
    getStaticParam(&mStartSignTimer_s, "StartSignTimer");
    getStaticParam(&mStartASName_s, "StartASName");
    getStaticParam(&mSignASName_s, "SignASName");
}

bool OctarockBalloon::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489f04u, 0x10489f08u, 0x10088f90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487868u, 0x10487864u, 0x10088f80u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048784cu, 0x10487850u, 0x10088f70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10088f60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10088f50u>>(type);
}

bool OctarockBalloon::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02103bc8u, this, heap);
}
void OctarockBalloon::leave_() { botw::abi::tail_call<void>(0x02103f08u, this); }

BOTW_EXPORT(0x0233ea10, &OctarockBalloon::init_);
BOTW_EXPORT(0x0233f308, &OctarockBalloon::leave_);
BOTW_EXPORT(0x0233f30c, &OctarockBalloon::loadParams_);

BOTW_EXPORT(0x0233e9bc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02103b74u>);
BOTW_EXPORT(0x0233f66c, &OctarockBalloon::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
