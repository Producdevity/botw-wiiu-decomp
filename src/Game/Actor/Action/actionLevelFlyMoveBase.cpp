// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLevelFlyMoveBase.h"

namespace uking::action {

bool LevelFlyMoveBase::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489698u, 0x1048969cu, 0x10079288u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10079278u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10079268u>>(type);
}

BOTW_EXPORT(0x022e3718, &LevelFlyMoveBase::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
