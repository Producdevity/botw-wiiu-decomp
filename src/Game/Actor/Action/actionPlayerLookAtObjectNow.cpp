// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionPlayerLookAtObjectNow.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLookAtObjectNow::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0ccu, 0x1048a0d0u, 0x1008ec24u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048a0c4u, 0x1048a0c8u, 0x1008ec14u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x1008ec04u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x1008ebf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x1008ebe4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1008ebd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1008ebc4u>>(type);
}

bool PlayerLookAtObjectNow::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02caf1f4u, this, heap);
}
void PlayerLookAtObjectNow::loadParams_() { botw::abi::tail_call<void>(0x02caf1f8u, this); }

BOTW_EXPORT(0x0235e214, &PlayerLookAtObjectNow::init_);
BOTW_EXPORT(0x0235e218, &PlayerLookAtObjectNow::loadParams_);
BOTW_EXPORT(0x0235e164, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02caf05cu>);
BOTW_EXPORT(0x0235e4e4, &PlayerLookAtObjectNow::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0235e100,
            &constructActionWithPad<PlayerLookAtObjectNow, 0x1008ec48u, 0x02caeff8u, 0x70u>);

} // namespace uking::action
