// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionForkASTrgWeaponDrop.h"

#include "Game/Actor/Action/actionCommon.h"

namespace uking::action {

bool ForkASTrgWeaponDrop::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x10488970u, 0x10488974u, 0x1004edb4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x1004eda4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1004ed94u>>(type);
}

bool ForkASTrgWeaponDrop::init_(sead::Heap* heap) { return true; }

void ForkASTrgWeaponDrop::leave_() {}

void ForkASTrgWeaponDrop::enter_(ksys::act::ai::InlineParamPack* params) {
    (void)params;
    mFlags.set(Flag_Changeable);
}

BOTW_EXPORT(0x021f5428, &ForkASTrgWeaponDrop::enter_);
BOTW_EXPORT(0x021f5c70, &ForkASTrgWeaponDrop::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x021f53cc, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x021f5420, &ForkASTrgWeaponDrop::init_);
BOTW_EXPORT(0x021f5674, &ForkASTrgWeaponDrop::leave_);

} // namespace uking::action
