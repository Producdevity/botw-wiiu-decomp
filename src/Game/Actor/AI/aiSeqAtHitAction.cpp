#include "Game/Actor/AI/aiSeqAtHitAction.h"

namespace uking::ai {

bool SeqAtHitAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d900u, 0x1048d904u, 0x1014f084u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b1b4u, 0x1048b1b8u, 0x1014f074u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014f064u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014f054u>>(type);
}

void SeqAtHitAction::loadParams_() { botw::abi::call<void>(0x028986c0u, this); }

bool SeqAtHitAction::isChangeable() const { return SeqTwoAction::isChangeable(); }

BOTW_EXPORT(0x0288ec5c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0288ee44, &aiPostLeave);
BOTW_EXPORT(0x0288ef4c, &SeqAtHitAction::checkDerivedRuntimeTypeInfo);

BOTW_EXPORT(0x0288ed38, &SeqAtHitAction::loadParams_);
BOTW_EXPORT(0x0288ee50, &SeqAtHitAction::isChangeable);

} // namespace uking::ai
