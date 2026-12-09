#include "Game/Actor/AI/aiGanonBattleRoot.h"

namespace uking::ai {

bool GanonBattleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c0c4u, 0x1048c0c8u, 0x100fbf80u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100fbf70u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100fbf60u>>(type);
}

BOTW_EXPORT(0x02634644, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x02635628, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02635664, &aiPostLeave);
BOTW_EXPORT(0x02635670, &GanonBattleRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
