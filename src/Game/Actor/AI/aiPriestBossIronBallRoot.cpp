#include "Game/Actor/AI/aiPriestBossIronBallRoot.h"

namespace uking::ai {

bool PriestBossIronBallRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d408u, 0x1048d404u, 0x1013faf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048d0d8u, 0x1048d0dcu, 0x1013fa48u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013fa38u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013fa28u>>(type);
}

BOTW_EXPORT(0x0282ad20, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0282ad5c, &aiPostLeave);
BOTW_EXPORT(0x0282ad7c, &PriestBossIronBallRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
