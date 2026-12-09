// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionGrab.h"

namespace uking::action {

void Grab::loadParams_() {
    botw::abi::call<void>(0x023fea2cu, this); // base::loadParams_
    getStaticParam(&mGrabIdx_s, "GrabIdx");
    getStaticParam(&mCheckRadius_s, "CheckRadius");
    getStaticParam(&mCheckSpeed_s, "CheckSpeed");
    getStaticParam(&mAttOffset_s, "AttOffset");
}

bool Grab::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104891ecu, 0x104891f0u, 0x10066558u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487388u, 0x10487384u, 0x10066548u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10066538u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10066528u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10066518u>>(type);
}

BOTW_EXPORT(0x02266eb0, &Grab::loadParams_);

BOTW_EXPORT(0x022672e0, &Grab::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02267420, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
