#include "Game/Actor/AI/aiZoraHeroSoulGiftRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool ZoraHeroSoulGiftRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026a7f90u, this, heap);
}

void ZoraHeroSoulGiftRoot::calc_() {
    botw::abi::call<void>(0x026a80e8u, this);
    s32 timer = mGiftTimer;
    if (timer != 0) {
        --timer;
        mGiftTimer = timer;
        if (timer == 1)
            mIsGiftReady = true;
    }
}

bool ZoraHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3d8u, 0x1048e3dcu, 0x10178358u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c1b0u, 0x1048c1b4u, 0x10178348u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10178338u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10178328u>>(type);
}

void ZoraHeroSoulGiftRoot::loadParams_() { botw::abi::call<void>(0x026a82ccu, this); }

bool ZoraHeroSoulGiftRoot::handleMessage_(const ksys::Message& message) {
    if (msgType(message) == 0x0800007bu) {
        mIsGiftReady = true;
        return true;
    }
    return botw::abi::call<bool>(0x026a8898u, this, &message);
}

BOTW_EXPORT(0x029ac200, &ksys::act::ai::ActionBase::destroyBaseDefault<0x026a7f3cu>);
BOTW_EXPORT(0x029ac254, &ZoraHeroSoulGiftRoot::init_);
BOTW_EXPORT(0x029ac2a8, &ZoraHeroSoulGiftRoot::calc_);
BOTW_EXPORT(0x029ac62c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029ac668, &aiPostLeave);
BOTW_EXPORT(0x029ac674, &ZoraHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x029ac344, &ZoraHeroSoulGiftRoot::loadParams_);
BOTW_EXPORT(0x029ac348, &ZoraHeroSoulGiftRoot::handleMessage_);

} // namespace uking::ai
