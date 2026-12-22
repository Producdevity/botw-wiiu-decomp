// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionStepDoubleLargeAttack.h"

#include "Game/Actor/Action/actionCommon.h"
#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

void StepDoubleLargeAttack::destroy(StepDoubleLargeAttack* self, u32 flags) {
    if (!self)
        return;

    detail::writeField<u32>(self, 0x40, 0x100a9838u);
    if (void* obj = detail::readPtr<void>(self, 0x38); obj != nullptr)
        detail::vcallAt<void>(obj, 0x1c, 0x64, detail::fieldPtr(self, 0x30));

    botw::abi::call<void>(ksys::act::ai::ActionBase::kParamPackDtor, &self->mParams, 2u);
    if ((flags & 1u) != 0u)
        botw::abi::call<void>(ksys::act::ai::ActionBase::kOperatorDelete, self);
}

bool StepDoubleLargeAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a978u, 0x1048a97cu, 0x100a9870u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487f38u, 0x10487f3cu, 0x100a9860u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100a9828u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100a9818u>>(type);
}

BOTW_EXPORT(0x023fafd0, &StepDoubleLargeAttack::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x023fb0cc, &StepDoubleLargeAttack::destroy);

BOTW_EXPORT(0x023faec8,
            &constructActionWithPad<StepDoubleLargeAttack, 0x100a9880u, 0x023f9d34u, 0x7cu>);

} // namespace uking::action
