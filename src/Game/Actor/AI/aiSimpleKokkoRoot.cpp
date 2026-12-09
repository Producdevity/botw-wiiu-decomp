// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiSimpleKokkoRoot.h"

namespace uking::ai {

bool SimpleKokkoRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048da78u, 0x1048da7cu, 0x10153958u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10153948u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10153938u>>(type);
}

void SimpleKokkoRoot::leave_() {}

void SimpleKokkoRoot::loadParams_() {
    getStaticParam(&mAliveTime_s, "AliveTime");
    getAITreeVariable(&mAttackTargetActorLink_a, "AttackTargetActorLink");
}

BOTW_EXPORT(0x028a4a00, &SimpleKokkoRoot::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x028a4608, &SimpleKokkoRoot::leave_);
BOTW_EXPORT(0x028a460c, &SimpleKokkoRoot::loadParams_);

} // namespace uking::ai
