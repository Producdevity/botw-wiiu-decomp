// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionNPCBuyHorse.h"

namespace uking::action {

bool NPCBuyHorse::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10489c90u, 0x10489c94u, 0x10081d44u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10081d34u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10081d24u>>(type);
}

void NPCBuyHorse::loadParams_() { getAITreeVariable(&mEventBindUnit_a, "EventBindUnit"); }

BOTW_EXPORT(0x0230e510, &NPCBuyHorse::loadParams_);
BOTW_EXPORT(0x0230de7c, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0230e630, &NPCBuyHorse::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
