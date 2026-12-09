#include "Game/Actor/AI/aiPreyReaction.h"

namespace uking::ai {

bool PreyReaction::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d0c8u, 0x1048d0ccu, 0x10139418u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10139408u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101393f8u>>(type);
}

BOTW_EXPORT(0x027f99d4, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027fa968, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027fa9a4, &aiPostLeave);
BOTW_EXPORT(0x027fab80, &PreyReaction::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
