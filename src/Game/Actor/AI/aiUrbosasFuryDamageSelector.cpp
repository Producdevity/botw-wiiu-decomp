#include "Game/Actor/AI/aiUrbosasFuryDamageSelector.h"

namespace uking::ai {

bool UrbosasFuryDamageSelector::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048e128u, 0x1048e12cu, 0x1016d200u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1016d1f0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1016d1e0u>>(type);
}

BOTW_EXPORT(0x0294b628, (&constructAiZero<UrbosasFuryDamageSelector, kAiCtor, 0x1016d288u>));
BOTW_EXPORT(0x0294b68c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0294b988, &aiHandlePendingChildChange);
BOTW_EXPORT(0x0294b9c4, &aiPostLeave);
BOTW_EXPORT(0x0294b9d0, &UrbosasFuryDamageSelector::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
