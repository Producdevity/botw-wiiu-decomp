// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNPCMoveToRailPoint.h"

namespace uking::ai {

void NPCMoveToRailPoint::loadParams_() {
    getDynamicParam(&mRailPointIndex_d, "RailPointIndex");
    getDynamicParam(&mIsTurnToRailPointDir_d, "IsTurnToRailPointDir");
    getDynamicParam(&mIsAlignmentAnchor_d, "IsAlignmentAnchor");
    getDynamicParam(&mRailUniqueName_d, "RailUniqueName");
    getDynamicParam(&mASName_d, "ASName");
}

bool NPCMoveToRailPoint::init_(sead::Heap* heap) { return true; }

void NPCMoveToRailPoint::leave_() {}

bool NPCMoveToRailPoint::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce80u, 0x1048ce84u, 0x101300b0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x101300a0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x10130090u>>(type);
}

BOTW_EXPORT(0x027b2880, &NPCMoveToRailPoint::loadParams_);

BOTW_EXPORT(0x027b213c, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027b2190, &NPCMoveToRailPoint::init_);
BOTW_EXPORT(0x027b287c, &NPCMoveToRailPoint::leave_);
BOTW_EXPORT(0x027b35bc, &NPCMoveToRailPoint::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
