#include "Game/Actor/AI/aiSeqPredictOctarockAttack.h"

namespace uking::ai {

bool SeqPredictOctarockAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d970u, 0x1048d974u, 0x101503e8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101503d8u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101503c8u>>(type);
}

BOTW_EXPORT(0x028937a0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0289494c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02894988, &aiPostLeave);
BOTW_EXPORT(0x02894994, &SeqPredictOctarockAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
