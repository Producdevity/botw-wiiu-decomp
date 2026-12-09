// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerHellStartWait.h"

namespace uking::action {

bool PlayerHellStartWait::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ff44u, 0x10490fe4u, 0x101d0904u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101d08f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101d08e4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101d08d4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101d08c4u>>(type);
}

BOTW_EXPORT(0x02c991b8, &PlayerHellStartWait::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x02c992f8, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
