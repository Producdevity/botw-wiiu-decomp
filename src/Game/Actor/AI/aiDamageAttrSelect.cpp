// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiDamageAttrSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool DamageAttrSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048b918u, 0x1048b91cu, 0x100de97cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100de96cu>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100de95cu>>(type);
}

bool DamageAttrSelect::init_(sead::Heap* heap) { return true; }

void DamageAttrSelect::leave_() {}

void DamageAttrSelect::loadParams_() {
    getStaticParam(&mKeyAttribute_s, "KeyAttribute");
    getStaticParam(&mOption_s, "Option");
}

bool DamageAttrSelect::isFinished() const { return forwardChildBool<0x2cu>(this); }

bool DamageAttrSelect::isFailed() const { return forwardChildBool<0x24u>(this); }

BOTW_EXPORT(0x0255acfc, &DamageAttrSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0255aa08, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x0255aa5c, &DamageAttrSelect::init_);
BOTW_EXPORT(0x0255abc8, &DamageAttrSelect::leave_);
BOTW_EXPORT(0x0255abcc, &DamageAttrSelect::loadParams_);

BOTW_EXPORT(0x0255adb8, &DamageAttrSelect::isFinished);
BOTW_EXPORT(0x0255adf4, &DamageAttrSelect::isFailed);

BOTW_EXPORT(0x0255a998, (&constructAiZero<DamageAttrSelect, kAiCtor, 0x100de9c0u>));

} // namespace uking::ai
