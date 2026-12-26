#include "Game/Actor/AI/aiAssassinBossAttackSeq.h"

namespace uking::ai {

bool AssassinBossAttackSeq::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b400u, 0x1048b404u, 0x100cd594u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x100cd584u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100cd574u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100cd564u>>(type);
}

void AssassinBossAttackSeq::loadParams_() { botw::abi::call<void>(0x028986c0u, this); }

bool AssassinBossAttackSeq::isChangeable() const { return SeqTwoAction::isChangeable(); }

BOTW_EXPORT(0x024ea58c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x024ea764, &aiPostLeave);
BOTW_EXPORT(0x024ea874, &AssassinBossAttackSeq::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x024ea528, (&constructAiZero<AssassinBossAttackSeq, 0x02898410u, 0x100cd5d0u, 0x0u>));
BOTW_EXPORT(0x024ea6bc, &AssassinBossAttackSeq::loadParams_);
BOTW_EXPORT(0x024ea770, &AssassinBossAttackSeq::isChangeable);

} // namespace uking::ai
