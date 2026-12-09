#include "Game/Actor/AI/aiSeqHiddenOctarockSearch.h"

namespace uking::ai {

bool SeqHiddenOctarockSearch::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d938u, 0x1048d93cu, 0x1014fa34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1014fa24u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1014fa14u>>(type);
}

BOTW_EXPORT(0x0289165c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x028919d8, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02891a14, &aiPostLeave);
BOTW_EXPORT(0x02891a20, &SeqHiddenOctarockSearch::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
