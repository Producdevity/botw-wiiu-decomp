#include "Game/Actor/AI/aiZoraHeroRelicBattleRoot.h"

namespace uking::ai {

bool ZoraHeroRelicBattleRoot::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e3d0u, 0x1048e3d4u, 0x1017811cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1017810cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x101780fcu>>(type);
}

BOTW_EXPORT(0x029abffc, &aiHandlePendingChildChange);
BOTW_EXPORT(0x029ac038, &aiPostLeave);
BOTW_EXPORT(0x029ac058, &ZoraHeroRelicBattleRoot::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
