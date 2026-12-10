// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Player/Action/actionPlayerTalk.h"

namespace uking::action {

bool PlayerTalk::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10490084u, 0x10491128u, 0x101db0f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048999cu, 0x104899a0u, 0x101db0e0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x101db0d0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x101db0c0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101db0b0u>>(type);
}

void PlayerTalk::loadParams_() { getDynamicParam(&mGreetingType_d, "GreetingType"); }

BOTW_EXPORT(0x02ce92c0, &PlayerTalk::loadParams_);
BOTW_EXPORT(0x02ce989c, &PlayerTalk::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
