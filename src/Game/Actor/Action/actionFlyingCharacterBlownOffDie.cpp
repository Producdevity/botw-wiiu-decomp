// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionFlyingCharacterBlownOffDie.h"

#include "Game/Actor/Action/actionCommon.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool FlyingCharacterBlownOffDie::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104886a4u, 0x104886a8u, 0x10047abcu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048869cu, 0x104886a0u, 0x10047aacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10488680u, 0x1048867cu, 0x10047a9cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10047a8cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10047a7cu>>(type);
}

bool FlyingCharacterBlownOffDie::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x021d6bfcu, this, heap);
}
void FlyingCharacterBlownOffDie::calc_() { botw::abi::tail_call<void>(0x021d6da8u, this); }
void FlyingCharacterBlownOffDie::leave_() { botw::abi::tail_call<void>(0x021d6dacu, this); }
void FlyingCharacterBlownOffDie::loadParams_() { botw::abi::tail_call<void>(0x021d6db0u, this); }

void FlyingCharacterBlownOffDie::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    botw::abi::call<void>(0x021d6c00u, this);
    botw::abi::call<void>(0x02b62e04u, detail::ptrOf(mActor));
}

BOTW_EXPORT(0x021d74b0, &FlyingCharacterBlownOffDie::enter_);
BOTW_EXPORT(0x021d74ac, &FlyingCharacterBlownOffDie::init_);
BOTW_EXPORT(0x021d74e4, &FlyingCharacterBlownOffDie::calc_);
BOTW_EXPORT(0x021d74e8, &FlyingCharacterBlownOffDie::leave_);
BOTW_EXPORT(0x021d74ec, &FlyingCharacterBlownOffDie::loadParams_);
BOTW_EXPORT(0x021d7458, &ksys::act::ai::ActionBase::destroyBaseDefault<0x021d6ba8u>);
BOTW_EXPORT(0x021d760c, &FlyingCharacterBlownOffDie::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x021d73f4,
            &constructActionWithPad<FlyingCharacterBlownOffDie, 0x10047ae4u, 0x021d6accu, 0x64u>);

} // namespace uking::action
