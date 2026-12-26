#include "Game/Actor/AI/aiSeqTwoAction.h"

#include "Game/Actor/AI/aiGuest.h"

namespace uking::ai {

bool SeqTwoAction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x101514acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015149cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015148cu>>(type);
}

bool SeqTwoAction::isChangeable() const {
    if (*rawPtr(mIsNotChangeable_s) != 0u)
        return false;
    const auto* child = vcallSelf<const ksys::act::ai::ActionBase*, 0xd4u>(this);
    if (virtualCall<u32>(child, 0x0Cu, 5) != 0u)
        return true;
    if (*rawPtr(mIsEndChangeable_s) == 0u)
        return false;
    return virtualCall<u32>(child, 0x0Cu, 4) != 0u || virtualCall<u32>(child, 0x0Cu, 3) != 0u;
}

BOTW_EXPORT(0x02898410, (&constructAiZero<SeqTwoAction, kAiCtor, 0x10151544u>));
BOTW_EXPORT(0x0289504c, &SeqTwoAction::isChangeable);
BOTW_EXPORT(0x02898210, &SeqTwoAction::isChangeable);
BOTW_EXPORT(0x02898aa8, &SeqTwoAction::isChangeable);
BOTW_EXPORT(0x0289898c, &aiPostLeave);
BOTW_EXPORT(0x02898998, &SeqTwoAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02898a54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
