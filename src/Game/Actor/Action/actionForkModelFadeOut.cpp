// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkModelFadeOut.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool ForkModelFadeOut::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488c18u, 0x10488c1cu, 0x10055be0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487c80u, 0x10487c84u, 0x10055bd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10055bc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10055bb0u>>(type);
}

bool ForkModelFadeOut::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x0221d9ecu, this, heap);
}
void ForkModelFadeOut::calc_() { botw::abi::tail_call<void>(0x0221da14u, this); }
void ForkModelFadeOut::leave_() { botw::abi::tail_call<void>(0x0221da18u, this); }
void ForkModelFadeOut::loadParams_() { botw::abi::tail_call<void>(0x0221da1cu, this); }

void ForkModelFadeOut::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x0221d9f4u, this);
    detail::writeField<u8>(detail::ptrOf(mActor), 0x434, static_cast<u8>(1u));
}

bool ForkModelFadeOut::handleMessage_(const ksys::Message& message) {
    const auto* msg_type = detail::vcallAt<const be<u32>*>(&message, 0x00, 0x24);
    if (static_cast<u32>(*msg_type) != 0x03000010u)
        return false;
    botw::abi::call<void>(0x0221da90u, this);
    return true;
}

BOTW_EXPORT(0x02212b50, &ForkModelFadeOut::enter_);
BOTW_EXPORT(0x02212b4c, &ForkModelFadeOut::init_);
BOTW_EXPORT(0x02212b88, &ForkModelFadeOut::calc_);
BOTW_EXPORT(0x02212b8c, &ForkModelFadeOut::leave_);
BOTW_EXPORT(0x02212b90, &ForkModelFadeOut::loadParams_);
BOTW_EXPORT(0x02212b94, &ForkModelFadeOut::handleMessage_);
BOTW_EXPORT(0x02212af8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x0221d998u>);
BOTW_EXPORT(0x02212ce0, &ForkModelFadeOut::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02212a94, &constructActionWithPad<ForkModelFadeOut, 0x10055bf8u, 0x0221d928u, 0x8u>);

} // namespace uking::action
