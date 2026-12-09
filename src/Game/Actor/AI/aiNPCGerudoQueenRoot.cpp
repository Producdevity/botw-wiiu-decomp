// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCGerudoQueenRoot.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void NPCGerudoQueenRoot::loadParams_() {
    botw::abi::call<void>(0x027bdaacu, this); // uking::ai::NPCRoot::loadParams_
    getMapUnitParam(&mIsOnHelmet_m, "IsOnHelmet");
}

bool NPCGerudoQueenRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce48u, 0x1048ce4cu, 0x1012ebd0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b4f8u, 0x1048b4fcu, 0x1012ebc0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012ebb0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012eba0u>>(type);
}

BOTW_EXPORT(0x027a0738, &NPCGerudoQueenRoot::loadParams_);

BOTW_EXPORT(0x027a086c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027a0910, &NPCGerudoQueenRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
