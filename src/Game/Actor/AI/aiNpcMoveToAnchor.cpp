// Adapted from zeldaret/botw (see CREDITS.md) and verified against Wii U v208.
#include "Game/Actor/AI/aiNpcMoveToAnchor.h"

namespace uking::ai {

void NpcMoveToAnchor::loadParams_() {
    getDynamicParam(&mIsTurnToAnchorDir_d, "IsTurnToAnchorDir");
    getDynamicParam(&mIsAlignmentAnchor_d, "IsAlignmentAnchor");
    getDynamicParam(&mAnchorName_d, "AnchorName");
    getDynamicParam(&mAnchorUniqueName_d, "AnchorUniqueName");
    getDynamicParam(&mASKeyName_d, "ASKeyName");
}

bool NpcMoveToAnchor::init_(sead::Heap* heap) { return true; }

void NpcMoveToAnchor::leave_() {}

bool NpcMoveToAnchor::checkDerivedRuntimeTypeInfo(
    const sead::RuntimeTypeInfo::Interface* type) const {
    return sead::RuntimeTypeInfo::checkChain<
        sead::RuntimeTypeInfo::TypeNode<0x1048ce78u, 0x1048ce7cu, 0x1012fea0u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed8u, 0x10486e88u, 0x1012fe90u>,
        sead::RuntimeTypeInfo::TypeNode<0x10485ed0u, 0x10486d38u, 0x1012fe80u>>(type);
}

BOTW_EXPORT(0x027b13f4, &NpcMoveToAnchor::loadParams_);

BOTW_EXPORT(0x027b0c74, &ksys::act::ai::ActionBase::destroyBaseDefault<0x037b7d90u>);
BOTW_EXPORT(0x027b0cc8, &NpcMoveToAnchor::init_);
BOTW_EXPORT(0x027b13f0, &NpcMoveToAnchor::leave_);
BOTW_EXPORT(0x027b1f74, &NpcMoveToAnchor::checkDerivedRuntimeTypeInfo);

} // namespace uking::ai
