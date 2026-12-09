// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiGolemPartsSelect.h"
#include "Game/Actor/AI/aiSkeleton.h"

namespace uking::ai {

bool GolemPartsSelect::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048c288u, 0x1048c28cu, 0x10102cf4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x10102ce4u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10102cd4u>>(type);
}

bool GolemPartsSelect::init_(sead::Heap* heap) { return true; }

void GolemPartsSelect::leave_() {}

void GolemPartsSelect::loadParams_() {
    getStaticParam(&mArmRModelMatrialName_s, "ArmRModelMatrialName");
    getStaticParam(&mArmLModelMatrialName_s, "ArmLModelMatrialName");
}

bool GolemPartsSelect::isFinished() const { return forwardOrFlagBool<0x01u, 0x2cu>(this); }

bool GolemPartsSelect::isFailed() const { return forwardOrFlagBool<0x02u, 0x24u>(this); }

BOTW_EXPORT(0x0265e3ec, &GolemPartsSelect::checkDerivedRuntimeTypeInfo);
BOTW_EXPORT(0x0265decc, &GolemPartsSelect::init_);
BOTW_EXPORT(0x0265e2b8, &GolemPartsSelect::leave_);
BOTW_EXPORT(0x0265e2bc, &GolemPartsSelect::loadParams_);

BOTW_EXPORT(0x0265e4a8, &GolemPartsSelect::isFinished);
BOTW_EXPORT(0x0265e50c, &GolemPartsSelect::isFailed);

} // namespace uking::ai
