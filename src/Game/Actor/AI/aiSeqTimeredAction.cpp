#include "Game/Actor/AI/aiSeqTimeredAction.h"

namespace uking::ai {

bool SeqTimeredAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d68cu, 0x1048d688u, 0x10150de4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10150dd4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10150dc4u>>(type);
}

BOTW_EXPORT(0x02896bfc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02896e28, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02896e64, &aiPostLeave);
BOTW_EXPORT(0x02896e70, &SeqTimeredAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
