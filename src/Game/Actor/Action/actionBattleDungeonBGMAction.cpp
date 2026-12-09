#include "Game/Actor/Action/actionBattleDungeonBGMAction.h"

namespace uking::action {

bool BattleDungeonBGMAction::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048fbd8u, 0x10493fd0u, 0x102d0e48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x102d0e38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x102d0e28u>>(type);
}

BOTW_EXPORT(0x034fd438, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x034fd5e0, &BattleDungeonBGMAction::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
