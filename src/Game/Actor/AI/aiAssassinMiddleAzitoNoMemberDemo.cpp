// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiAssassinMiddleAzitoNoMemberDemo.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool AssassinMiddleAzitoNoMemberDemo::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b4b8u, 0x1048b4bcu, 0x100cff20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cff10u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cff00u>>(type);
}

bool AssassinMiddleAzitoNoMemberDemo::init_(sead::Heap* heap) { return true; }

void AssassinMiddleAzitoNoMemberDemo::leave_() {
    virtualCall<void>(rawPtr(mActor), 0x0e8u, 92u, 0u, 0.0f);
}

bool AssassinMiddleAzitoNoMemberDemo::handleMessage_(const ksys::Message& msg) {
    if (!aiIsCurrentChildRaw(this, rodataStr<0x100cffccu>("待機")) || mIsDemoBlocked != 0)
        return false;
    return botw::abi::call<bool>(0x02b33a1cu, mMessageHandler, &msg);
}

void AssassinMiddleAzitoNoMemberDemo::loadParams_() {
    getStaticParam(&mDelayTimeMin_s, "DelayTimeMin");
    getStaticParam(&mDelayTimeMax_s, "DelayTimeMax");
}

BOTW_EXPORT(0x024faea0, &AssassinMiddleAzitoNoMemberDemo::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x024fa3c8, &AssassinMiddleAzitoNoMemberDemo::init_);
BOTW_EXPORT(0x024fa9b8, &AssassinMiddleAzitoNoMemberDemo::leave_);
BOTW_EXPORT(0x024fa9d8, &AssassinMiddleAzitoNoMemberDemo::loadParams_);
BOTW_EXPORT(0x024faa4c, &AssassinMiddleAzitoNoMemberDemo::handleMessage_);

} // namespace uking::ai
