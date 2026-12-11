#include "Game/Actor/AI/aiSeqOctarockWigReaction.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SeqOctarockWigReaction::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x028964b4u, this, heap);
}

bool SeqOctarockWigReaction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d968u, 0x1048d96cu, 0x10150288u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d958u, 0x1048d95cu, 0x10150278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10150268u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10150258u>>(type);
}

void SeqOctarockWigReaction::loadParams_() { botw::abi::call<void>(0x028966b0u, this); }

bool SeqOctarockWigReaction::isChangeable() const {
    if (*rawPtr(mIsNotChangeable_s) != 0u)
        return false;
    if (botw::abi::call<u32>(0x037b7e30u, this) != 0u)
        return true;
    if (*rawPtr(mIsEndChangeable_s) == 0u)
        return false;
    const auto* child = vcallSelf<const ksys::act::ai::ActionBase*, 0xd4u>(this);
    return virtualCall<u32>(child, 0x0Cu, 4) != 0u || virtualCall<u32>(child, 0x0Cu, 3) != 0u;
}

BOTW_EXPORT(0x028933d8, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02896460u>);
BOTW_EXPORT(0x02893538, &SeqOctarockWigReaction::isChangeable);
BOTW_EXPORT(0x0289342c, &SeqOctarockWigReaction::init_);
BOTW_EXPORT(0x0289352c, &aiPostLeave);
BOTW_EXPORT(0x0289360c, &SeqOctarockWigReaction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x02893374, (&constructAiZero<SeqOctarockWigReaction, 0x028963d4u, 0x101502a0u, 0x0u>));
BOTW_EXPORT(0x02893484, &SeqOctarockWigReaction::loadParams_);

} // namespace uking::ai
