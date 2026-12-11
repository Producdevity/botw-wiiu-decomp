#include "Game/Actor/AI/aiRitoHeroSoulGiftRoot.h"
#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool RitoHeroSoulGiftRoot::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x026a7f90u, this, heap);
}

void RitoHeroSoulGiftRoot::enter_(ksys::act::ai::InlineParamPack* params) {
    if (!botw::abi::call<bool>(0x0378da88u, mActorLink)) {
        if (void* mgr = rawPtr(botw::global_at<gptr<void>, 0x10467c3cu>())) {
            virtualCall<void>(&mActorName, 0x04u, 2u);
            botw::GuestLocal<sead::SafeString> key(rawPtr(mActorName.mStringTop));
            if (void* found = botw::abi::call<void*>(0x02e39a44u, mgr, key.ptr())) {
                botw::abi::call<void>(0x0378dce8u, mActorLink, found, 0u);
            }
        }
    }
    mFlag7C = 0u;
    botw::abi::call<void>(0x028754bcu, this);
    botw::abi::call<void>(0x026a801cu, this, params);
}

void RitoHeroSoulGiftRoot::leave_() { botw::abi::call<void>(0x026a82acu, this); }

bool RitoHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d7e0u, 0x1048d7e4u, 0x1014b394u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048c1b0u, 0x1048c1b4u, 0x1014b374u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014b364u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014b354u>>(type);
}

BOTW_EXPORT(0x028754b8, &RitoHeroSoulGiftRoot::init_);
BOTW_EXPORT(0x02875664, &RitoHeroSoulGiftRoot::enter_);
BOTW_EXPORT(0x02875818, &RitoHeroSoulGiftRoot::leave_);
BOTW_EXPORT(0x02875cec, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02875d28, &aiPostLeave);
BOTW_EXPORT(0x02875d34, &RitoHeroSoulGiftRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
