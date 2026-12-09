#include "Game/Actor/AI/aiPriestBossBowEquiped.h"

namespace uking::ai {

void PriestBossBowEquiped::leave_() { botw::abi::call<void>(0x025254a8u, this); }

bool PriestBossBowEquiped::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048d2f0u, 0x1048d2f4u, 0x1013c44cu>,
        sead::RuntimeTypeInfo::TypeNode<0x1048b6bcu, 0x1048b6c0u, 0x1013c43cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1013c42cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1013c41cu>>(type);
}

BOTW_EXPORT(0x0280fedc, &PriestBossBowEquiped::leave_);
BOTW_EXPORT(0x02810158, &aiHandlePendingChildChange);
BOTW_EXPORT(0x02810194, &aiPostLeave);
BOTW_EXPORT(0x028101a0, &PriestBossBowEquiped::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
