#include "Game/Actor/AI/aiSeqTwoAction.h"

namespace uking::ai {

bool SeqTwoAction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x101514acu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1015149cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1015148cu>>(type);
}

BOTW_EXPORT(0x02898410, (&constructAiZero<SeqTwoAction, kAiCtor, 0x10151544u>));
BOTW_EXPORT(0x0289898c, &aiPostLeave);
BOTW_EXPORT(0x02898998, &SeqTwoAction::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02898a54, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);

} // namespace uking::ai
