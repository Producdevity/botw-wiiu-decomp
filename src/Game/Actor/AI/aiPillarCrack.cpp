#include "Game/Actor/AI/aiPillarCrack.h"

namespace uking::ai {

bool PillarCrack::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cffcu, 0x1048d000u, 0x10136be4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10136bacu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10136b9cu>>(type);
}

BOTW_EXPORT(0x027e807c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x027e80b8, &aiPostLeave);
BOTW_EXPORT(0x027e80c4, &PillarCrack::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
