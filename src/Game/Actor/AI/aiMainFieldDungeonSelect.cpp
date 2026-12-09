#include "Game/Actor/AI/aiMainFieldDungeonSelect.h"

namespace uking::ai {

bool MainFieldDungeonSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048cbf0u, 0x1048cbf4u, 0x1012615cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012614cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012613cu>>(type);
}

BOTW_EXPORT(0x0275d268, (&constructAiZero<MainFieldDungeonSelect, kAiCtor, 0x101261fcu>));
BOTW_EXPORT(0x0275d2cc, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0275dc10, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0275dc4c, &aiPostLeave);
BOTW_EXPORT(0x0275dc58, &MainFieldDungeonSelect::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
