// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerLookAtObject.h"

#include "Game/Actor/Action/actionSkeleton.h"

namespace uking::action {

bool PlayerLookAtObject::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048a0c4u, 0x1048a0c8u, 0x101d3ea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x104899a4u, 0x104899a8u, 0x101d3e90u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d3e80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d3e70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d3e60u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d3e50u>>(type);
}

bool PlayerLookAtObject::init_(sead::Heap* heap) {
    return botw::abi::tail_call<bool>(0x02432944u, this, heap);
}
void PlayerLookAtObject::loadParams_() { botw::abi::tail_call<void>(0x02432958u, this); }

BOTW_EXPORT(0x02caf1f4, &PlayerLookAtObject::init_);
BOTW_EXPORT(0x02caf1f8, &PlayerLookAtObject::loadParams_);
BOTW_EXPORT(0x02caf05c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x024328f0u>);
BOTW_EXPORT(0x02caf5e4, &PlayerLookAtObject::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02caeff8,
            &constructActionWithPad<PlayerLookAtObject, 0x101d3ec4u, 0x02432724u, 0x70u>);

} // namespace uking::action
