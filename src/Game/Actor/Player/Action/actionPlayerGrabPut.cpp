// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerGrabPut.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

void PlayerGrabPut::loadParams_() { getStaticParam(&mPutStartFrmae_s, "PutStartFrmae"); }

bool PlayerGrabPut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff0cu, 0x10490facu, 0x101cf0b4u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101cf0a4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101cf084u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101cf074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101cf064u>>(type);
}

bool PlayerGrabPut::isChangeable() const { return false; }

void PlayerGrabPut::leave_() {
    detail::writeField<u8>(detail::ptrOf(mActor), 0xfc4, static_cast<u8>(0u));
    botw::abi::tail_call<void>(0x02d4b63cu, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x02c904f0, &PlayerGrabPut::leave_);
BOTW_EXPORT(0x02c9050c, &PlayerGrabPut::loadParams_);

BOTW_EXPORT(0x02c90810, &PlayerGrabPut::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c90950, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x02c909a4, &PlayerGrabPut::isChangeable);

} // namespace uking::action
