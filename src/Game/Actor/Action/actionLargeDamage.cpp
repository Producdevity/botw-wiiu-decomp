// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionLargeDamage.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool LargeDamage::checkDerivedRuntimeTypeInfo(const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x104898b4u, 0x104898b8u, 0x10076d40u>,
        sead::RuntimeTypeInfo::TypeNode<0x10487130u, 0x10487158u, 0x10076d30u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x10076d20u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10076d10u>>(type);
}

void LargeDamage::loadParams_() { getStaticParam(&mActionTime_s, "ActionTime"); }

bool LargeDamage::isChangeable() const {
    u32 val_1 = detail::readField<u32>(this, 0x38);
    return (((val_1 ^ 1u) == 0 ? 1u : 0u)) != 0;
}

BOTW_EXPORT(0x022cdd78, &LargeDamage::isChangeable);
BOTW_EXPORT(0x022ce058, &LargeDamage::loadParams_);
BOTW_EXPORT(0x022ce188, &LargeDamage::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x022ce288, &ksys::act::ai::ActionBase::destroyActionDefault);

} // namespace uking::action
