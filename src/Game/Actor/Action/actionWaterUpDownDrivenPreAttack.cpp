// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionWaterUpDownDrivenPreAttack.h"

namespace uking::action {

bool WaterUpDownDrivenPreAttack::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048afb4u, 0x1048afb0u, 0x100bc074u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048afa8u, 0x1048afacu, 0x100bc064u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100bc054u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100bc044u>>(type);
}

BOTW_EXPORT(0x02461c4c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02461168u>);
BOTW_EXPORT(0x024623d4, &WaterUpDownDrivenPreAttack::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
