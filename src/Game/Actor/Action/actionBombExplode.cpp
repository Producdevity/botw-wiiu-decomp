// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionBombExplode.h"

namespace uking::action {

bool BombExplode::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10487a68u, 0x10487a6cu, 0x10026cd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10026cc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10026cb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10026ca0u>>(type);
}

BOTW_EXPORT(0x0211dc90, &BombExplode::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0211dd8c, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
