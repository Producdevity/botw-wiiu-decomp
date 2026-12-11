// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForestGiantWakeUp.h"

#include "Game/Actor/Action/actionSkeleton.h"
#include "Game/Actor/Action/actorCastView.h"

namespace uking::action {

namespace {

struct ForestGiantActorView {
    BOTW_PAD(0x00, 0x708);
    be<u8> mSleepFlags{};
};
BOTW_CHECK_OFFSET(ForestGiantActorView, mSleepFlags, 0x708);

} // namespace

bool ForestGiantWakeUp::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104887a4u, 0x104887a8u, 0x1004a878u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487364u, 0x10487368u, 0x1004a868u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048735cu, 0x10487360u, 0x1004a858u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004a848u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004a838u>>(type);
}

bool ForestGiantWakeUp::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x023572e4u, this, heap);
}

void ForestGiantWakeUp::enter_(ksys::act::ai::InlineParamPack* params) {
    botw::abi::call<void>(0x023572e8u, this, params);
    if (auto* giant = dynamicCastActor<ForestGiantActorView, 0x10485ce0u, 0x10485ce4u, 0x1004a898u>(
            detail::ptrOf(mActor))) {
        giant->mSleepFlags = static_cast<u8>(static_cast<u8>(giant->mSleepFlags) & ~1u);
    }
}

void ForestGiantWakeUp::calc_() { botw::abi::tail_call<void>(0x023572ecu, this); }
void ForestGiantWakeUp::loadParams_() { botw::abi::tail_call<void>(0x02357398u, this); }

BOTW_EXPORT(0x021e1c4c, &ForestGiantWakeUp::init_);
BOTW_EXPORT(0x021e1c50, &ForestGiantWakeUp::enter_);
BOTW_EXPORT(0x021e1ce4, &ForestGiantWakeUp::calc_);
BOTW_EXPORT(0x021e1d88, &ForestGiantWakeUp::loadParams_);
BOTW_EXPORT(0x021e1bf8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02357290u>);
BOTW_EXPORT(0x021e1e6c, &ForestGiantWakeUp::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021e1b94,
            &constructActionWithPad<ForestGiantWakeUp, 0x1004a8b0u, 0x0235722cu, 0x24u>);

} // namespace uking::action
