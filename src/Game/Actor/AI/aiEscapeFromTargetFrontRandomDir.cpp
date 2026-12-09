// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiEscapeFromTargetFrontRandomDir.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

void EscapeFromTargetFrontRandomDir::loadParams_() {
    botw::abi::call<void>(0x02607194u, this); // uking::ai::EscapeFromTargetFront::loadParams_
    getStaticParam(&mInverseDirRatio_s, "InverseDirRatio");
}

bool EscapeFromTargetFrontRandomDir::init_(sead::Heap* heap) {
    return botw::abi::call<bool>(0x02606a54u, this, heap);
}

void EscapeFromTargetFrontRandomDir::leave_() { botw::abi::call<void>(0x02607190u, this); }

bool EscapeFromTargetFrontRandomDir::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048bf1cu, 0x1048bf20u, 0x100f5714u>,
        sead::RuntimeTypeInfo::TypeNode<0x1048bf18u, 0x1048bf14u, 0x100f5704u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x100f56f4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x100f56e4u>>(type);
}

BOTW_EXPORT(0x02607814, &EscapeFromTargetFrontRandomDir::loadParams_);

BOTW_EXPORT(0x026077b0, &ksys::act::ai::ActionBase::destroyBaseDefault<0x02606a00u>);
BOTW_EXPORT(0x02607804, &EscapeFromTargetFrontRandomDir::init_);
BOTW_EXPORT(0x02607810, &EscapeFromTargetFrontRandomDir::leave_);
BOTW_EXPORT(0x0260795c, &aiHandlePendingChildChange);
BOTW_EXPORT(0x026079a4, &EscapeFromTargetFrontRandomDir::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
