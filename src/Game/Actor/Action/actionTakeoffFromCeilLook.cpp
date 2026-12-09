// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/Action/actionTakeoffFromCeilLook.h"

namespace uking::action {

void TakeoffFromCeilLook::loadParams_() {
    getStaticParam(&mDescentSpeed_s, "DescentSpeed");
    getStaticParam(&mAccRatio_s, "AccRatio");
    getStaticParam(&mRotSpeed_s, "RotSpeed");
    getStaticParam(&mRotRatio_s, "RotRatio");
    getStaticParam(&mPosReduceRatio_s, "PosReduceRatio");
    getStaticParam(&mRotReduceRatio_s, "RotReduceRatio");
}

bool TakeoffFromCeilLook::init_(sead::Heap* heap) { return true; }

void TakeoffFromCeilLook::leave_() {}

bool TakeoffFromCeilLook::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ab98u, 0x1048ab94u, 0x100afaf0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed4u, 0x10486d3cu, 0x100afae0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100afad0u>>(type);
}

BOTW_EXPORT(0x0241d744, &TakeoffFromCeilLook::loadParams_);

BOTW_EXPORT(0x0241d100, &ksys::act::ai::ActionBase::destroyActionDefault);
BOTW_EXPORT(0x0241d154, &TakeoffFromCeilLook::init_);
BOTW_EXPORT(0x0241d740, &TakeoffFromCeilLook::leave_);
BOTW_EXPORT(0x0241d92c, &TakeoffFromCeilLook::checkDerivedRuntimeTypeInfo);

} // namespace uking::action
